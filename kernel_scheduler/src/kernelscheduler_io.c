#include "kernelscheduler_io.h"

// ------------------------------------------------------------------
// Acepta conexiones de CPU (canal dispatch) e IO.
// La CPU manda NUEVA_CPU + cpu_id  → registra socket_cpu, deja socket_interrupt pendiente.
// La IO manda NUEVA_IO              → crea t_io_conexion y arranca atender_io.
// ------------------------------------------------------------------
void *aceptar_conexion_io(void *arg) {
    (void)arg;
    while (1) {
        int *socket_cliente = malloc(sizeof(int));
        *socket_cliente = esperar_cliente(server_kernel_scheduler, kernelscheduler_logger, "cliente");
        if (*socket_cliente == -1) { free(socket_cliente); continue; }

        int mod_id = handshake_servidor(*socket_cliente);
        if (mod_id < 0) {
            log_error(kernelscheduler_logger, "Handshake inválido — módulo desconocido en dispatch");
            close(*socket_cliente); free(socket_cliente); continue;
        }

        pthread_t hilo;

        if (mod_id == MOD_CPU) {
            uint32_t cpu_id;
            if (recv(*socket_cliente, &cpu_id, sizeof(uint32_t), MSG_WAITALL) <= 0) {
                log_error(kernelscheduler_logger, "Error al leer cpu_id en canal dispatch");
                close(*socket_cliente); free(socket_cliente); continue;
            }
            log_info(kernelscheduler_logger, "## Nueva CPU (id=%u) en canal dispatch (socket %d)",
                     cpu_id, *socket_cliente);

            t_cpu_conexion *cpu = malloc(sizeof(t_cpu_conexion));
            cpu->socket_cpu       = *socket_cliente;
            cpu->socket_interrupt = -1; // se completa cuando llega el canal de interrupt
            cpu->cpu_id           = cpu_id;
            cpu->ocupada          = false;
            cpu->pid_ejecutando   = 0;
            free(socket_cliente);

            pthread_mutex_lock(&mutex_cpus);
            list_add(cpus_conectadas, cpu);
            pthread_mutex_unlock(&mutex_cpus);
            // cpu_libre se postea en aceptar_interrupt_cpu, al completar ambos canales

            pthread_create(&hilo, NULL, atender_cpu, cpu);
            pthread_detach(hilo);

        } else if (mod_id == MOD_IO) {
            log_info(kernelscheduler_logger, "## Nuevo dispositivo IO conectado (socket %d)", *socket_cliente);

            t_io_conexion *io = malloc(sizeof(t_io_conexion));
            io->socket_io      = *socket_cliente;
            io->ocupada        = false;
            io->pid_atendiendo = 0;
            free(socket_cliente);

            pthread_mutex_lock(&mutex_ios);
            list_add(ios_conectadas, io);
            pthread_mutex_unlock(&mutex_ios);

            pthread_create(&hilo, NULL, atender_io, io);
            pthread_detach(hilo);

        } else {
            log_warning(kernelscheduler_logger, "Tipo de cliente desconocido en dispatch: %d", mod_id);
            close(*socket_cliente); free(socket_cliente);
        }
    }
    return NULL;
}

// ------------------------------------------------------------------
// Acepta conexiones de CPU en el canal exclusivo de interrupciones.
// La CPU manda cpu_id → busca el t_cpu_conexion
// correspondiente y completa el socket_interrupt.
// ------------------------------------------------------------------
void *aceptar_interrupt_cpu(void *arg) {
    (void)arg;
    while (1) {
        int socket = esperar_cliente(server_interrupt, kernelscheduler_logger, "CPU-interrupt");
        if (socket == -1) continue;

        int mod_id = handshake_servidor(socket);
        if (mod_id != MOD_CPU) {
            log_error(kernelscheduler_logger, "Protocolo inesperado o handshake inválido en canal interrupt");
            close(socket); continue;
        }

        uint32_t cpu_id;
        if (recv(socket, &cpu_id, sizeof(uint32_t), MSG_WAITALL) <= 0) {
            log_error(kernelscheduler_logger, "Error al leer cpu_id en canal interrupt");
            close(socket); continue;
        }

        // Buscar la CPU registrada en el canal dispatch
        t_cpu_conexion *cpu = NULL;
        pthread_mutex_lock(&mutex_cpus);
        for (int i = 0; i < list_size(cpus_conectadas); i++) {
            t_cpu_conexion *c = list_get(cpus_conectadas, i);
            if (c->cpu_id == cpu_id && c->socket_interrupt == -1) {
                cpu = c; break;
            }
        }
        if (cpu) cpu->socket_interrupt = socket;
        pthread_mutex_unlock(&mutex_cpus);

        if (!cpu) {
            log_error(kernelscheduler_logger,
                      "Canal interrupt: no se encontró CPU con id=%u", cpu_id);
            close(socket); continue;
        }

        log_info(kernelscheduler_logger,
                 "## CPU id=%u completó ambos canales (interrupt socket %d)", cpu_id, socket);
        // Ahora sí la CPU está lista para recibir trabajo
        sem_post(&cpu_libre);
    }
    return NULL;
}

// ------------------------------------------------------------------
// Espera señales de IO: PID (uint32_t) + ok (uint8_t) por trabajo completado.
// ------------------------------------------------------------------
void *atender_io(void *arg) {
    t_io_conexion *io = (t_io_conexion *)arg;
    int socket = io->socket_io;

    while (1) {
        uint32_t pid;
        if (recv(socket, &pid, sizeof(uint32_t), MSG_WAITALL) <= 0) {
            log_info(kernelscheduler_logger, "IO desconectado (socket %d)", socket);
            break;
        }
        uint8_t ok;
        recv(socket, &ok, sizeof(uint8_t), MSG_WAITALL);

        log_info(kernelscheduler_logger, "## (%d) IO finalizado", pid);

        // Mover proceso de BLOCK a READY
        t_pcb *pcb = NULL;
        pthread_mutex_lock(&mutex_block);
        for (int i = 0; i < list_size(cola_block); i++) {
            t_pcb *p = list_get(cola_block, i);
            if (p->pid == pid) { pcb = p; break; }
        }
        pthread_mutex_unlock(&mutex_block);

        if (pcb) {
            mover_pcb_entre_colas(cola_block, &mutex_block,
                                   colas_ready[pcb->nivel_cmn], &mutex_colas_ready[pcb->nivel_cmn],
                                   pcb, READY);
            sem_post(&sem_ready);
        } else {
            log_error(kernelscheduler_logger, "## (%d) PCB no encontrado en cola BLOCK", pid);
        }

        // Despachar el próximo pendiente si lo hay, o marcar IO como libre
        pthread_mutex_lock(&mutex_pendientes_io);
        t_io_pendiente *pendiente = NULL;
        if (!list_is_empty(cola_pendientes_io)) {
            pendiente = list_remove_by_index(cola_pendientes_io, 0);
        }
        pthread_mutex_unlock(&mutex_pendientes_io);

        if (pendiente) {
            pthread_mutex_lock(&mutex_ios);
            io->ocupada        = true;
            io->pid_atendiendo = pendiente->pid;
            pthread_mutex_unlock(&mutex_ios);

            send(socket, &pendiente->pid,    sizeof(uint32_t), 0);
            send(socket, &pendiente->op,     sizeof(int),      0);
            send(socket, &pendiente->tiempo, sizeof(uint32_t), 0);
            log_info(kernelscheduler_logger, "## (%d) IO delegado desde cola pendiente", pendiente->pid);
            free(pendiente);
        } else {
            pthread_mutex_lock(&mutex_ios);
            io->ocupada        = false;
            io->pid_atendiendo = 0;
            pthread_mutex_unlock(&mutex_ios);
        }
    }

    pthread_mutex_lock(&mutex_ios);
    list_remove_element(ios_conectadas, io);
    pthread_mutex_unlock(&mutex_ios);
    close(socket);
    free(io);
    return NULL;
}

// ------------------------------------------------------------------
// Recibe mensajes de la CPU por el canal dispatch.
// ------------------------------------------------------------------
void *atender_cpu(void *arg) {
    t_cpu_conexion *cpu = (t_cpu_conexion *)arg;
    int socket = cpu->socket_cpu;

    while (1) {
        int cod_op = recibir_operacion(socket);
        if (cod_op <= 0) {
            log_info(kernelscheduler_logger, "CPU desconectada (dispatch socket %d)", socket);
            break;
        }

        switch (cod_op) {

            case PROCESO_FINALIZO: {
                uint32_t pid;
                recv(socket, &pid, sizeof(uint32_t), MSG_WAITALL);
                log_info(kernelscheduler_logger, "## (%d) Proceso finalizado", pid);

                t_pcb *pcb = NULL;
                pthread_mutex_lock(&mutex_exec);
                for (int i = 0; i < list_size(cola_exec); i++) {
                    t_pcb *p = list_get(cola_exec, i);
                    if (p->pid == pid) { pcb = p; break; }
                }
                pthread_mutex_unlock(&mutex_exec);

                if (pcb) {
                    mover_pcb_entre_colas(cola_exec, &mutex_exec,
                                          cola_exit, &mutex_exit, pcb, EXIT);
                    sem_post(&sem_exit);
                }

                pthread_mutex_lock(&mutex_cpus);
                cpu->ocupada        = false;
                cpu->pid_ejecutando = 0;
                pthread_mutex_unlock(&mutex_cpus);
                sem_post(&cpu_libre);
                break;
            }

            case RTA_INTERRUPCION: {
                uint32_t pid, pc, ax, bx, cx, dx, si, di;
                int nivel_cmn;
                recv(socket, &pid,      sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &pc,       sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &ax,       sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &bx,       sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &cx,       sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &dx,       sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &si,       sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &di,       sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &nivel_cmn, sizeof(int),     MSG_WAITALL);

                log_info(kernelscheduler_logger,
                         "## (%d) Contexto post-interrupción recibido (PC=%d)", pid, pc);

                t_pcb *pcb = NULL;
                pthread_mutex_lock(&mutex_exec);
                for (int i = 0; i < list_size(cola_exec); i++) {
                    t_pcb *p = list_get(cola_exec, i);
                    if (p->pid == pid) { pcb = p; break; }
                }
                pthread_mutex_unlock(&mutex_exec);

                if (pcb) {
                    pcb->registros.PC = pc;
                    pcb->registros.AX = ax;
                    pcb->registros.BX = bx;
                    pcb->registros.CX = cx;
                    pcb->registros.DX = dx;
                    pcb->registros.SI = si;
                    pcb->registros.DI = di;

                    bool fue_desalojo;
                    pthread_mutex_lock(&mutex_hubo_desalojo);
                    fue_desalojo  = hubo_desalojo;
                    hubo_desalojo = false;
                    pthread_mutex_unlock(&mutex_hubo_desalojo);

                    // CMN: quantum expirado en RR → bajar de nivel
                    if (!fue_desalojo && algoritmos_colas[pcb->nivel_cmn] == ALG_RR) {
                        if (pcb->nivel_cmn + 1 < n_niveles_cmn)
                            pcb->nivel_cmn++;
                    }

                    mover_pcb_entre_colas(cola_exec, &mutex_exec,
                                          colas_ready[pcb->nivel_cmn], &mutex_colas_ready[pcb->nivel_cmn],
                                          pcb, READY);
                    sem_post(&sem_ready);
                    if (fue_desalojo) sem_post(&sem_hubo_desalojo);
                }

                pthread_mutex_lock(&mutex_cpus);
                cpu->ocupada        = false;
                cpu->pid_ejecutando = 0;
                pthread_mutex_unlock(&mutex_cpus);
                sem_post(&cpu_libre);
                break;
            }

            case SYSCALL_SLEEP: {
                uint32_t pid, tiempo;
                uint32_t pc, ax, bx, cx, dx, si, di;
                int nivel_cmn;
                recv(socket, &pid,       sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &tiempo,    sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &pc,        sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &ax,        sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &bx,        sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &cx,        sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &dx,        sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &si,        sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &di,        sizeof(uint32_t), MSG_WAITALL);
                recv(socket, &nivel_cmn, sizeof(int),      MSG_WAITALL);

                log_info(kernelscheduler_logger, "## (%d) SLEEP %d ms → BLOCK", pid, tiempo);

                t_pcb *pcb = NULL;
                pthread_mutex_lock(&mutex_exec);
                for (int i = 0; i < list_size(cola_exec); i++) {
                    t_pcb *p = list_get(cola_exec, i);
                    if (p->pid == pid) { pcb = p; break; }
                }
                pthread_mutex_unlock(&mutex_exec);

                if (pcb) {
                    pcb->registros.PC = pc; pcb->registros.AX = ax;
                    pcb->registros.BX = bx; pcb->registros.CX = cx;
                    pcb->registros.DX = dx; pcb->registros.SI = si;
                    pcb->registros.DI = di;
                    mover_pcb_entre_colas(cola_exec, &mutex_exec,
                                          cola_block, &mutex_block, pcb, BLOCK);
                }

                pthread_mutex_lock(&mutex_cpus);
                cpu->ocupada        = false;
                cpu->pid_ejecutando = 0;
                pthread_mutex_unlock(&mutex_cpus);
                sem_post(&cpu_libre);

                // Delegar al primer IO libre
                t_io_conexion *io_libre = NULL;
                pthread_mutex_lock(&mutex_ios);
                for (int i = 0; i < list_size(ios_conectadas); i++) {
                    t_io_conexion *d = list_get(ios_conectadas, i);
                    if (!d->ocupada) { io_libre = d; break; }
                }
                if (io_libre) {
                    io_libre->ocupada        = true;
                    io_libre->pid_atendiendo = pid;
                }
                pthread_mutex_unlock(&mutex_ios);

                if (io_libre) {
                    send(io_libre->socket_io, &pid,    sizeof(uint32_t), 0);
                    int op = SLEEP_OP;
                    send(io_libre->socket_io, &op,     sizeof(int),      0);
                    send(io_libre->socket_io, &tiempo, sizeof(uint32_t), 0);
                    log_info(kernelscheduler_logger, "## (%d) Sleep delegado a IO", pid);
                } else {
                    t_io_pendiente *pendiente = malloc(sizeof(t_io_pendiente));
                    pendiente->pid    = pid;
                    pendiente->tiempo = tiempo;
                    pendiente->op     = SLEEP_OP;
                    pthread_mutex_lock(&mutex_pendientes_io);
                    list_add(cola_pendientes_io, pendiente);
                    pthread_mutex_unlock(&mutex_pendientes_io);
                    log_warning(kernelscheduler_logger, "## (%d) No hay IO libre, encolado en espera", pid);
                }
                break;
            }

            default:
                log_warning(kernelscheduler_logger, "Código desconocido desde CPU dispatch: %d", cod_op);
        }
    }

    pthread_mutex_lock(&mutex_cpus);
    cpu->ocupada        = false;
    cpu->pid_ejecutando = 0;
    int socket_interrupt  = cpu->socket_interrupt;
    cpu->socket_interrupt = -1;   // señal a otros hilos: canal cerrado
    list_remove_element(cpus_conectadas, cpu);
    pthread_mutex_unlock(&mutex_cpus);

    close(socket);
    if (socket_interrupt != -1) close(socket_interrupt);
    return NULL;
}
