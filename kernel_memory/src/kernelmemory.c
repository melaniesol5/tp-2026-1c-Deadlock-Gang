#include "kernelmemory.h"
#include "kernelmemory_swap.h"

void *atender_scheduler(void *arg) {
    int socket = *(int *)arg;
    free(arg);
    log_info(kernel_memory_logger, "## Kernel Scheduler conectado");
    // TODO: recv de CREAR_PROCESO y demás operaciones
    (void)socket;
    return NULL;
}

void *atender_cpu(void *arg) {
    int socket = *(int *)arg;
    free(arg);
    log_info(kernel_memory_logger, "## CPU conectada");
    // TODO: recv de FETCH_INSTR, LEER_MEMORIA, ESCRIBIR_MEMORIA
    (void)socket;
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
