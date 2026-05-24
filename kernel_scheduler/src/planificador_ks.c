#include "planificador_ks.h"

char *estado_to_string(t_estado_proceso estado) {
    switch (estado) {
        case NEW:        return "NEW";
        case READY:      return "READY";
        case EXEC:       return "EXEC";
        case BLOCK:      return "BLOCK";
        case SUSP_BLOCK: return "SUSP_BLOCK";
        case SUSP_READY: return "SUSP_READY";
        case EXIT:       return "EXIT";
        default:         return "DESCONOCIDO";
    }
}

t_pcb *tomar_primer_pcb_de_cola(t_list *lista, pthread_mutex_t *mutex) {
    pthread_mutex_lock(mutex);
    if (list_is_empty(lista)) {
        pthread_mutex_unlock(mutex);
        return NULL;
    }
    t_pcb *pcb = list_get(lista, 0);
    pthread_mutex_unlock(mutex);
    return pcb;
}

void agregar_pcb_a_cola(t_list *cola, pthread_mutex_t *mutex,
                         t_pcb *pcb, t_estado_proceso nuevo_estado) {
    pthread_mutex_lock(mutex);
    if (pcb->estado != nuevo_estado) {
        log_info(kernelscheduler_logger,
                 "## (%d) Pasa del estado %s al estado %s",
                 pcb->pid,
                 estado_to_string(pcb->estado),
                 estado_to_string(nuevo_estado));
        pcb->estado = nuevo_estado;
    }
    list_add(cola, pcb);
    pthread_mutex_unlock(mutex);
}

void mover_pcb_entre_colas(t_list *cola_origen, pthread_mutex_t *mutex_origen,
                            t_list *cola_destino, pthread_mutex_t *mutex_destino,
                            t_pcb *pcb, t_estado_proceso nuevo_estado) {
    pthread_mutex_lock(mutex_origen);
    list_remove_element(cola_origen, pcb);
    pthread_mutex_unlock(mutex_origen);

    agregar_pcb_a_cola(cola_destino, mutex_destino, pcb, nuevo_estado);
}

void planificar(void) {
    pthread_t th_new, th_ready, th_exec, th_exit, th_block;
    pthread_create(&th_new,   NULL, hilo_new,   NULL);
    pthread_create(&th_ready, NULL, hilo_ready, NULL);
    pthread_create(&th_exec,  NULL, hilo_exec,  NULL);
    pthread_create(&th_exit,  NULL, hilo_exit,  NULL);
    pthread_create(&th_block, NULL, hilo_block, NULL);
    pthread_detach(th_new);
    pthread_detach(th_ready);
    pthread_detach(th_exec);
    pthread_detach(th_exit);
    pthread_detach(th_block);
    log_info(kernelscheduler_logger, "Planificador iniciado (5 hilos de cola)");
}

void *hilo_new(void *arg) {
    (void)arg;
    while (1) {
        sem_wait(&sem_new);

        t_pcb *pcb = tomar_primer_pcb_de_cola(cola_new, &mutex_new);
        if (!pcb) continue;

        pcb->nivel_cmn = 0; // nuevo proceso: entra al nivel de mayor prioridad

        mover_pcb_entre_colas(cola_new,         &mutex_new,
                               colas_ready[0],  &mutex_colas_ready[0],
                               pcb, READY);

        sem_post(&sem_ready);
    }
    return NULL;
}

void *hilo_ready(void *arg) {
    (void)arg;
    while (1) {
        sem_wait(&sem_ready);

        pthread_mutex_lock(&mutex_hubo_desalojo);
        bool pendiente = hubo_desalojo;
        pthread_mutex_unlock(&mutex_hubo_desalojo);
        if (pendiente) {
            sem_wait(&sem_hubo_desalojo);
        }

        if (strcasecmp(QUEUE_PREEMPTION, "TRUE") == 0 && hay_que_replanificar()) {
            t_pcb *victima = NULL;
            int peor_nivel = -1;

            pthread_mutex_lock(&mutex_exec);
            for (int i = 0; i < list_size(cola_exec); i++) {
                t_pcb *p = list_get(cola_exec, i);
                if (p->nivel_cmn > peor_nivel) {
                    peor_nivel = p->nivel_cmn;
                    victima    = p;
                }
            }
            pthread_mutex_unlock(&mutex_exec);

            if (!victima) {
                sem_post(&sem_exec);
                continue;
            }

            t_cpu_conexion *cpu = NULL;
            pthread_mutex_lock(&mutex_cpus);
            for (int i = 0; i < list_size(cpus_conectadas); i++) {
                t_cpu_conexion *c = list_get(cpus_conectadas, i);
                if (c->pid_ejecutando == victima->pid && c->ocupada) {
                    cpu = c;
                    break;
                }
            }
            pthread_mutex_unlock(&mutex_cpus);

            if (!cpu) {
                sem_post(&sem_exec);
                continue;
            }

            pthread_mutex_lock(&mutex_hubo_desalojo);
            hubo_desalojo = true;
            pthread_mutex_unlock(&mutex_hubo_desalojo);
            
            enviar_interrupt_cpu(victima, cpu);
        } else {
            sem_post(&sem_exec);
        }
    }
    return NULL;
}

void *hilo_exec(void *arg) {
    (void)arg;
    while (1) {
        sem_wait(&sem_exec);
        sem_wait(&cpu_libre);

        t_pcb *pcb = obtener_pcb_CMN();
        if (!pcb) {
            sem_post(&cpu_libre);
            continue;
        }

        t_cpu_conexion *cpu = seleccionar_cpu_libre();
        if (!cpu) {
            log_error(kernelscheduler_logger,
                      "hilo_exec: no hay CPU libre (semáforo desincronizado)");
            sem_post(&cpu_libre);
            continue;
        }

        dispatch_pcb_a_cpu(pcb, cpu);

        pthread_mutex_lock(&mutex_hubo_desalojo);
        hubo_desalojo = false;
        pthread_mutex_unlock(&mutex_hubo_desalojo);
    }
    return NULL;
}

void *hilo_exit(void *arg) {
    (void)arg;
    while (1) {
        sem_wait(&sem_exit);

        t_pcb *pcb = tomar_primer_pcb_de_cola(cola_exit, &mutex_exit);
        if (!pcb) continue;

        pthread_mutex_lock(&mutex_exit);
        list_remove_element(cola_exit, pcb);
        pthread_mutex_unlock(&mutex_exit);

        log_info(kernelscheduler_logger, "## Finaliza el proceso %d", pcb->pid);
        free(pcb);
    }
    return NULL;
}

void *hilo_block(void *arg) {
    (void)arg;
    const uint32_t timeout_ms = (uint32_t)atoi(SUSPENSION_TIMEOUT);
    const uint32_t tick_us    = 500000; // 500 ms

    while (1) {
        usleep(tick_us);
        (void)timeout_ms;
    }
    return NULL;
}

t_pcb *obtener_pcb_FIFO(int nivel) {
    return tomar_primer_pcb_de_cola(colas_ready[nivel], &mutex_colas_ready[nivel]);
}

// RR -> FIFO dentro del nivel
t_pcb *obtener_pcb_RR(int nivel) {
    return tomar_primer_pcb_de_cola(colas_ready[nivel], &mutex_colas_ready[nivel]);
}

t_pcb *obtener_pcb_CMN(void) {
    for (int i = 0; i < n_niveles_cmn; i++) {
        pthread_mutex_lock(&mutex_colas_ready[i]);
        bool vacia = list_is_empty(colas_ready[i]);
        pthread_mutex_unlock(&mutex_colas_ready[i]);

        if (!vacia) {
            if (algoritmos_colas[i] == ALG_FIFO)
                return obtener_pcb_FIFO(i);
            else
                return obtener_pcb_RR(i);
        }
    }
    return NULL;
}

t_cpu_conexion *seleccionar_cpu_libre(void) {
    t_cpu_conexion *libre = NULL;
    pthread_mutex_lock(&mutex_cpus);
    for (int i = 0; i < list_size(cpus_conectadas); i++) {
        t_cpu_conexion *c = list_get(cpus_conectadas, i);
        if (!c->ocupada) { libre = c; break; }
    }
    pthread_mutex_unlock(&mutex_cpus);
    return libre;
}

typedef struct { uint32_t pid; int socket_cpu; } t_timer_args;

void dispatch_pcb_a_cpu(t_pcb *pcb, t_cpu_conexion *cpu) {
    pthread_mutex_lock(&mutex_cpus);
    cpu->ocupada        = true;
    cpu->pid_ejecutando = pcb->pid;
    pthread_mutex_unlock(&mutex_cpus);

    mover_pcb_entre_colas(colas_ready[pcb->nivel_cmn], &mutex_colas_ready[pcb->nivel_cmn],
                           cola_exec, &mutex_exec,
                           pcb, EXEC);

    t_paquete *paquete = crear_paquete();
    paquete->codigo_operacion = DESPACHAR_PCB;
    agregar_a_paquete(paquete, &pcb->pid,            sizeof(uint32_t));
    agregar_a_paquete(paquete, &pcb->registros.PC,   sizeof(uint32_t));
    agregar_a_paquete(paquete, &pcb->registros.AX,   sizeof(uint32_t));
    agregar_a_paquete(paquete, &pcb->registros.BX,   sizeof(uint32_t));
    agregar_a_paquete(paquete, &pcb->registros.CX,   sizeof(uint32_t));
    agregar_a_paquete(paquete, &pcb->registros.DX,   sizeof(uint32_t));
    agregar_a_paquete(paquete, &pcb->registros.SI,   sizeof(uint32_t));
    agregar_a_paquete(paquete, &pcb->registros.DI,   sizeof(uint32_t));
    agregar_a_paquete(paquete, &pcb->nivel_cmn,      sizeof(int));
    enviar_paquete(paquete, cpu->socket_cpu);
    eliminar_paquete(paquete);

    log_info(kernelscheduler_logger, "## (%d) Se envía proceso a CPU (socket %d)",
             pcb->pid, cpu->socket_cpu);

    // Timer de q
    if (algoritmos_colas[pcb->nivel_cmn] == ALG_RR) {
        t_timer_args *args = malloc(sizeof(t_timer_args));
        args->pid        = pcb->pid;
        args->socket_cpu = cpu->socket_cpu;
        pthread_t th;
        pthread_create(&th, NULL, timer_quantum, args);
        pthread_detach(th);
    }
}

void *timer_quantum(void *arg) {
    t_timer_args *args = (t_timer_args *)arg;
    uint32_t pid        = args->pid;
    int      socket_cpu = args->socket_cpu;
    free(args);

    usleep((useconds_t)atoi(RR_QUANTUM) * 1000);

    pthread_mutex_lock(&mutex_cpus);
    t_cpu_conexion *cpu = NULL;
    for (int i = 0; i < list_size(cpus_conectadas); i++) {
        t_cpu_conexion *c = list_get(cpus_conectadas, i);
        if (c->socket_cpu == socket_cpu && c->pid_ejecutando == pid && c->ocupada) {
            cpu = c;
            break;
        }
    }
    pthread_mutex_unlock(&mutex_cpus);

    if (!cpu) return NULL;

    t_pcb *pcb = NULL;
    pthread_mutex_lock(&mutex_exec);
    for (int i = 0; i < list_size(cola_exec); i++) {
        t_pcb *p = list_get(cola_exec, i);
        if (p->pid == pid) { pcb = p; break; }
    }
    pthread_mutex_unlock(&mutex_exec);

    if (!pcb) return NULL;

    log_info(kernelscheduler_logger,
             "## (%d) Quantum agotado en nivel %d, enviando interrupción",
             pid, pcb->nivel_cmn);
    enviar_interrupt_cpu(pcb, cpu);
    return NULL;
}

bool hay_que_replanificar(void) {
    // Si hay CPU libre, nunca desalojar
    pthread_mutex_lock(&mutex_cpus);
    bool hay_cpu = false;
    for (int i = 0; i < list_size(cpus_conectadas); i++) {
        if (!((t_cpu_conexion *)list_get(cpus_conectadas, i))->ocupada) {
            hay_cpu = true;
            break;
        }
    }
    pthread_mutex_unlock(&mutex_cpus);
    if (hay_cpu) return false;

    int mejor_nivel_ready = -1;
    for (int i = 0; i < n_niveles_cmn; i++) {
        pthread_mutex_lock(&mutex_colas_ready[i]);
        bool vacia = list_is_empty(colas_ready[i]);
        pthread_mutex_unlock(&mutex_colas_ready[i]);
        if (!vacia) { mejor_nivel_ready = i; break; }
    }
    if (mejor_nivel_ready == -1) return false;

    int peor_nivel_exec = -1;
    pthread_mutex_lock(&mutex_exec);
    for (int i = 0; i < list_size(cola_exec); i++) {
        t_pcb *p = list_get(cola_exec, i);
        if (p->nivel_cmn > peor_nivel_exec) peor_nivel_exec = p->nivel_cmn;
    }
    pthread_mutex_unlock(&mutex_exec);

    return (mejor_nivel_ready < peor_nivel_exec);
}

void enviar_interrupt_cpu(t_pcb *pcb, t_cpu_conexion *cpu) {
    t_paquete *paquete = crear_paquete();
    paquete->codigo_operacion = INTERRUPCION;
    agregar_a_paquete(paquete, &pcb->pid, sizeof(uint32_t));
    enviar_paquete(paquete, cpu->socket_cpu);
    eliminar_paquete(paquete);

    log_info(kernelscheduler_logger,
             "## (%d) Interrupción enviada a CPU (socket %d)",
             pcb->pid, cpu->socket_cpu);
}