#include "io.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Uso: %s [archivo_config] [tipo]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    inicializar_io(argv[1]);
    // char *tipo = argv[2]; // STDIN, STDOUT o SLEEP (no usado por ahora)

    // Conectar al Kernel Scheduler
    socket_kernel_scheduler = crear_conexion(IP_KERNEL_SCHEDULER, PUERTO_KERNEL_SCHEDULER);
    if (socket_kernel_scheduler == -1) {
        log_error(io_logger, "No se pudo conectar con Kernel Scheduler");
        exit(EXIT_FAILURE);
    }
    handshake_cliente(socket_kernel_scheduler, io_logger, MOD_IO);
    log_info(io_logger, "## Conectado a Kernel Scheduler");

    // El socket es global — no se pasa por malloc/free, se usa directamente
    atender_scheduler(socket_kernel_scheduler);

    log_destroy(io_logger);
    config_destroy(io_config);
    return 0;
}

void* atender_scheduler(int socket) {
    while (1) {
        uint32_t pid;
        if (recv(socket, &pid, sizeof(uint32_t), MSG_WAITALL) <= 0) {
            log_error(io_logger, "Scheduler desconectado");
            return NULL;
        }
        int cod_op = recibir_operacion(socket);
        log_info(io_logger, "## PID: %d - Inicio de IO", pid);
        switch (cod_op) {
            case SLEEP_OP:
                atender_sleep(socket, pid);
                break;
            case STDIN_OP:
                atender_stdin(socket, pid);
                break;
            case STDOUT_OP:
                atender_stdout(socket, pid);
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

    // Responder al scheduler con PID + ok
    send(socket, &pid, sizeof(uint32_t), 0);
    uint8_t ok = 1;
    send(socket, &ok, sizeof(uint8_t), 0);
    log_info(io_logger, "## PID: %d - Fin de IO", pid);
}

void atender_stdout(int socket, uint32_t pid) {
    uint32_t tamanio;
    recv(socket, &tamanio, sizeof(uint32_t), MSG_WAITALL);
    char *contenido = malloc(tamanio + 1);
    recv(socket, contenido, tamanio, MSG_WAITALL);
    contenido[tamanio] = '\0';

    log_info(io_logger, "## PID: %d - %s", pid, contenido);
    free(contenido);

    send(socket, &pid, sizeof(uint32_t), 0);
    uint8_t ok = 1;
    send(socket, &ok, sizeof(uint8_t), 0);
    log_info(io_logger, "## PID: %d - Fin de IO", pid);
}

void atender_stdin(int socket, uint32_t pid) {
    uint32_t tamanio;
    recv(socket, &tamanio, sizeof(uint32_t), MSG_WAITALL);
    log_info(io_logger, "## PID: %d - Ingrese %d caracteres:", pid, tamanio);
    char *contenido = malloc(tamanio + 1);
    memset(contenido, '\0', tamanio + 1);
    fgets(contenido, tamanio + 1, stdin);
    contenido[strcspn(contenido, "\n")] = '\0';

    send(socket, &tamanio, sizeof(uint32_t), 0);
    free(contenido);

    send(socket, &pid, sizeof(uint32_t), 0);
    uint8_t ok = 1;
    send(socket, &ok, sizeof(uint8_t), 0);
    log_info(io_logger, "## PID: %d - Fin de IO", pid);
}
