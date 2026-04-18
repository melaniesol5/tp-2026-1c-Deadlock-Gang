#include "kernelscheduler_io.h"

void *aceptar_conexion_io(void *arg) {
    while (1) {
        int *socket_cliente_io = malloc(sizeof(int));
        *socket_cliente_io = esperar_cliente(server_kernel_scheduler, kernelscheduler_logger, "IO");
        handshake_servidor(*socket_cliente_io);
        pthread_t hilo_io;
        pthread_create(&hilo_io, NULL, atender_io, socket_cliente_io);
        pthread_detach(hilo_io);
    }
}
void *atender_io(void *arg) {
    int socket = *(int *)arg;
    free(arg);

    while(1) {
    }

    return NULL;
}