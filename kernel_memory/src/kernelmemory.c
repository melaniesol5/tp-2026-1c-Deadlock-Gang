#include "kernelmemory.h"

int main(int argc, char *argv[])
{
     if (argc < 2) {
        fprintf(stderr, "Uso: %s [archivo_config]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    inicializar_kernelmemory(argv[1]);

    // Levanta servidor y espera conexiones
    server_kernel_memory = iniciar_servidor(PUERTO_ESCUCHA, kernel_memory_logger, "Kernel Memory escuchando");
    log_info(kernel_memory_logger, "## Kernel Memory: servidor iniciado");

    // Esperar conexión del Scheduler
    int *socket_scheduler = malloc(sizeof(int));
    *socket_scheduler = esperar_cliente(server_kernel_memory, kernel_memory_logger, "Kernel Scheduler");
    log_info(kernel_memory_logger, "## Kernel Scheduler Conectado - FD del socket: %d", *socket_scheduler);

    free(socket_scheduler);
    return 0;
}
