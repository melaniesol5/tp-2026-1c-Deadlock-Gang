#include "io.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Uso: %s [archivo_config] [tipo]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    inicializar_io(argv[1]);
    char *tipo = argv[2]; //STDIN, STDOUT o SLEEP

    // Conectar al Kernel Scheduler
    socket_kernel_scheduler = crear_conexion(IP_KERNEL_SCHEDULER, PUERTO_KERNEL_SCHEDULER);
    handshake_cliente(socket_kernel_scheduler, io_logger);
    log_info(io_logger, "## Conectado a Kernel Scheduler");

    atender_scheduler(&socket_kernel_scheduler);

    while(1) {
    }
    log_destroy(io_logger);
    config_destroy(io_config);
    return 0;
}

void* atender_scheduler(int *socket_kernel_scheduler){


    while(1){
        uint32_t pid;
        if (recv(*socket_kernel_scheduler, &pid, sizeof(uint32_t), MSG_WAITALL) <= 0) {
            log_error(io_logger, "Scheduler desconectado");
            return NULL;
        }
        int cod_op = recibir_operacion(*socket_kernel_scheduler);
        log_info(io_logger, "## PID: %d - Inicio de IO", pid); 
        switch (cod_op) {
            case SLEEP:
                atender_sleep(*socket_kernel_scheduler, pid);
                break;
            case STDIN:
                atender_stdin(*socket_kernel_scheduler, pid);
                break;
            case STDOUT:
                atender_stdout(*socket_kernel_scheduler, pid);
                break;
            case -1:
                log_error(io_logger, "Error al recibir operación del Kernel Scheduler");
                return NULL;
            default:
                log_warning(io_logger, "Operación desconocida recibida del Kernel Scheduler: %d", cod_op);
                return NULL;
        }
    }
    return NULL;
}

void atender_sleep(int socket, uint32_t pid) {
    uint32_t tiempo;

    recv(socket, &tiempo, sizeof(uint32_t), MSG_WAITALL);
    log_info(io_logger, "## PID: %d - Haciendo sleep por %d milisegundos.", pid, tiempo);

    usleep(tiempo * 1000);

    uint8_t ok = 1;
    send(socket, &ok, sizeof(uint8_t), 0);
    log_info(io_logger, "## PID: %d - Fin de IO", pid);
}

void atender_stdout(int socket, uint32_t pid){
    uint32_t tamanio;
    recv(socket, &tamanio, sizeof(uint32_t), MSG_WAITALL);
    char *contenido = malloc(tamanio + 1);
    recv(socket, contenido, tamanio, MSG_WAITALL);
    contenido[tamanio] = '\0';

    log_info(io_logger, "## PID: %d - %s", pid, contenido);
    free(contenido);

    uint8_t ok = 1;
    send(socket, &ok, sizeof(uint8_t), 0);
    log_info(io_logger, "## PID: %d - Fin de IO", pid);
}  

void atender_stdin(int socket, uint32_t pid){
    uint32_t tamanio;
    recv(socket, &tamanio, sizeof(uint32_t), MSG_WAITALL);
    log_info(io_logger, "## PID: %d - Ingrese %d caracteres:", pid, tamanio);
    char *contenido = malloc(tamanio + 1);
    memset(contenido, '\0', tamanio + 1);
    fgets(contenido, tamanio + 1, stdin);
    contenido[strcspn(contenido, "\n")] = '\0';

    send(socket, contenido, tamanio, 0);
    free(contenido);
    log_info(io_logger, "## PID: %d - Fin de IO", pid);

}