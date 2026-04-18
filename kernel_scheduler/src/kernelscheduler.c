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
    log_info(kernelscheduler_logger, "## Conectado a Kernel Memory");

    // Handshake: el cliente manda 1, espera recibir 0 si todo OK
    int32_t handshake = 1;
    send(socket_kernel_memory, &handshake, sizeof(int32_t), 0);
    int32_t respuesta;
    recv(socket_kernel_memory, &respuesta, sizeof(int32_t), MSG_WAITALL);
    if (respuesta != 0) {
        log_error(kernelscheduler_logger, "Handshake con Kernel Memory fallido");
        exit(EXIT_FAILURE);
    }
    log_info(kernelscheduler_logger, "## Handshake con Kernel Memory OK");

    return 0;
}