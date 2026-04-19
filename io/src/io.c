#include "io.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Uso: %s [archivo_config] [tipo]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    inicializar_io(argv[1]);
    char *tipo = argv[2];

    // Conectar al Kernel Scheduler
    socket_kernel_scheduler = crear_conexion(IP_KERNEL_SCHEDULER, PUERTO_KERNEL_SCHEDULER);
    handshake_cliente(socket_kernel_scheduler, io_logger);
    log_info(io_logger, "## Conectado a Kernel Scheduler");

    while(1) {
    }
    log_destroy(io_logger);
    config_destroy(io_config);
    return 0;
}