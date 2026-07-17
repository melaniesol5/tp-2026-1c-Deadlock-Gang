#include "kernelmemory.h"
#include "kernelmemory_swap.h"

static t_proceso_memoria *buscar_proceso(uint32_t pid) {
    for (int i = 0; i < list_size(procesos_en_memoria); i++) {
        t_proceso_memoria *p = list_get(procesos_en_memoria, i);
        if (p->pid == pid) return p;
    }
    return NULL;
}

void *atender_scheduler(void *arg) {
    int socket = *(int *)arg;
    free(arg);
    log_info(kernel_memory_logger, "## Kernel Scheduler conectado");

    while (1) {
        int cod = recibir_operacion(socket);
        if (cod <= 0) break;

        if (cod != CREAR_PROCESO) {
            log_warning(kernel_memory_logger, "Operación inesperada del scheduler: %d", cod);
            continue;
        }

        int size;
        void *buf = recibir_buffer(&size, socket);

        uint32_t pid, len;
        memcpy(&pid, buf,                    sizeof(uint32_t));
        memcpy(&len, buf + sizeof(uint32_t), sizeof(uint32_t));
        char *path = (char *)buf + 2 * sizeof(uint32_t);

        char *full_path = malloc(strlen(SCRIPTS_BASEPATH) + strlen(path) + 2);
        sprintf(full_path, "%s/%s", SCRIPTS_BASEPATH, path);

        FILE *f = fopen(full_path, "r");
        if (!f) {
            log_error(kernel_memory_logger, "## PID: %d - No se pudo abrir %s", pid, full_path);
            free(full_path);
            free(buf);
            continue;
        }

        char linea[512];
        char **instrucciones = NULL;
        int n = 0;
        while (fgets(linea, sizeof(linea), f)) {
            linea[strcspn(linea, "\n")] = '\0';
            instrucciones = realloc(instrucciones, (n + 1) * sizeof(char *));
            instrucciones[n++] = strdup(linea);
        }
        fclose(f);
        free(full_path);
        free(buf);

        t_proceso_memoria *proc = malloc(sizeof(t_proceso_memoria));
        proc->pid             = pid;
        proc->instrucciones   = instrucciones;
        proc->n_instrucciones = n;

        pthread_mutex_lock(&mutex_procesos);
        list_add(procesos_en_memoria, proc);
        pthread_mutex_unlock(&mutex_procesos);

        log_info(kernel_memory_logger, "## PID: %d - Proceso Creado", pid);
    }
    return NULL;
}

void *atender_cpu(void *arg) {
    int socket = *(int *)arg;
    free(arg);
    log_info(kernel_memory_logger, "## CPU conectada");

    while (1) {
        int cod = recibir_operacion(socket);
        if (cod <= 0) break;

        switch (cod) {
            case FETCH_INSTR: {
                int size;
                void *buf = recibir_buffer(&size, socket);
                uint32_t pid, pc;
                memcpy(&pid, buf,                    sizeof(uint32_t));
                memcpy(&pc,  buf + sizeof(uint32_t), sizeof(uint32_t));
                free(buf);

                usleep((useconds_t)INSTRUCTION_DELAY * 1000);

                char *instruccion = NULL;
                pthread_mutex_lock(&mutex_procesos);
                t_proceso_memoria *proc = buscar_proceso(pid);
                if (proc && pc < (uint32_t)proc->n_instrucciones)
                    instruccion = proc->instrucciones[pc];
                pthread_mutex_unlock(&mutex_procesos);

                if (instruccion) {
                    log_info(kernel_memory_logger,
                             "## PID: %d - Obtener instrucción: %d - Instrucción: %s",
                             pid, pc, instruccion);
                    int ilen = (int)strlen(instruccion) + 1;
                    t_paquete *pkt = crear_paquete();
                    pkt->codigo_operacion = RTA_FETCH_INSTR;
                    agregar_a_paquete(pkt, instruccion, ilen);
                    enviar_paquete(pkt, socket);
                    eliminar_paquete(pkt);
                } else {
                    log_error(kernel_memory_logger,
                              "## PID: %d - PC=%d fuera de rango o proceso no encontrado", pid, pc);
                    // Mandamos EXIT para que la CPU finalice el proceso limpiamente
                    char *fin = "EXIT";
                    int ilen = 5;
                    t_paquete *pkt = crear_paquete();
                    pkt->codigo_operacion = RTA_FETCH_INSTR;
                    agregar_a_paquete(pkt, fin, ilen);
                    enviar_paquete(pkt, socket);
                    eliminar_paquete(pkt);
                }
                break;
            }

            case LEER_MEMORIA: {
                int size;
                void *buf = recibir_buffer(&size, socket);
                uint32_t pid;
                memcpy(&pid, buf, sizeof(uint32_t));
                free(buf);
                log_info(kernel_memory_logger, "## PID: %d - Lectura (mock OK)", pid);
                uint8_t ok = 1;
                t_paquete *pkt = crear_paquete();
                pkt->codigo_operacion = RTA_LEER_MEMORIA;
                agregar_a_paquete(pkt, &ok, sizeof(uint8_t));
                enviar_paquete(pkt, socket);
                eliminar_paquete(pkt);
                break;
            }

            case ESCRIBIR_MEMORIA: {
                int size;
                void *buf = recibir_buffer(&size, socket);
                uint32_t pid;
                memcpy(&pid, buf, sizeof(uint32_t));
                free(buf);
                log_info(kernel_memory_logger, "## PID: %d - Escritura (mock OK)", pid);
                uint8_t ok = 1;
                t_paquete *pkt = crear_paquete();
                pkt->codigo_operacion = RTA_ESCRIBIR_MEM;
                agregar_a_paquete(pkt, &ok, sizeof(uint8_t));
                enviar_paquete(pkt, socket);
                eliminar_paquete(pkt);
                break;
            }

            default:
                log_warning(kernel_memory_logger, "Operación desconocida desde CPU: %d", cod);
        }
    }
    return NULL;
}

void *atender_memory_stick(void *arg) {
    int socket = *(int *)arg;
    free(arg);
    // TODO: leer/escribir
    (void)socket;
    return NULL;
}

// Loop unificado: acepta cualquier cliente, lee su tipo y rutea
void *aceptar_conexiones(void *arg) {
    (void)arg;
    while (1) {
        int *sock = malloc(sizeof(int));
        *sock = esperar_cliente(server_kernel_memory, kernel_memory_logger, "cliente");
        if (*sock == -1) { free(sock); continue; }

        int mod_id = handshake_servidor(*sock);
        if (mod_id < 0) {
            log_error(kernel_memory_logger, "Handshake inválido — módulo desconocido");
            close(*sock); free(sock); continue;
        }

        pthread_t hilo;
        switch (mod_id) {
            case MOD_KERNEL_SCHEDULER:
                pthread_create(&hilo, NULL, atender_scheduler, sock);
                pthread_detach(hilo);
                break;
            case MOD_CPU:
                pthread_create(&hilo, NULL, atender_cpu, sock);
                pthread_detach(hilo);
                break;
            case MOD_SWAP:
                pthread_create(&hilo, NULL, atender_swap, sock);
                pthread_detach(hilo);
                break;
            case MOD_MEMORY_STICK:
                pthread_create(&hilo, NULL, atender_memory_stick, sock);
                pthread_detach(hilo);
                break;
            default:
                log_warning(kernel_memory_logger, "Módulo desconocido: %d", mod_id);
                close(*sock); free(sock);
        }
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s [archivo_config]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    inicializar_kernelmemory(argv[1]);

    server_kernel_memory = iniciar_servidor(PUERTO_ESCUCHA, kernel_memory_logger, "Kernel Memory escuchando");
    log_info(kernel_memory_logger, "## Kernel Memory: servidor iniciado");

    pthread_t hilo_aceptar;
    pthread_create(&hilo_aceptar, NULL, aceptar_conexiones, NULL);
    pthread_join(hilo_aceptar, NULL);

    return 0;
}
