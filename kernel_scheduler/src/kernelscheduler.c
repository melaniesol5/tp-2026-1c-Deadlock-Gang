#include "kernelscheduler.h"

int main(int argc, char *argv[])
{
    if (argc < 3) {
        fprintf(stderr, "Uso: %s [archivo_config] [path_proceso_inicial]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    inicializar_kernelscheduler(argv[1]);
    char *path_proceso_inicial = argv[2];

    // Conectarse a Kernel Memory
    socket_kernel_memory = crear_conexion(IP_KERNEL_MEMORY, PUERTO_KERNEL_MEMORY);
    if (socket_kernel_memory == -1) {
        log_error(kernelscheduler_logger, "No se pudo conectar con Kernel Memory");
        exit(EXIT_FAILURE);
    }
    handshake_cliente(socket_kernel_memory, kernelscheduler_logger);
    log_info(kernelscheduler_logger, "## Conectado a Kernel Memory");
  
    server_kernel_scheduler = iniciar_servidor(PUERTO_ESCUCHA, kernelscheduler_logger, "Kernel Scheduler escuchando");
    pthread_t hilo_io;
    pthread_create(&hilo_io, NULL, aceptar_conexion_io, NULL);
    pthread_join(hilo_io, NULL);

    return 0;
}