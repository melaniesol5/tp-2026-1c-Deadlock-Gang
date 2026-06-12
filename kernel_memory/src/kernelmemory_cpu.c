#include "kernelmemory_cpu.h"

void* aceptar_conexiones_cpu(void* arg) {
    while(1) {
        int *socket_cpu = malloc(sizeof(int));
        *socket_cpu = esperar_cliente(server_kernel_memory, kernel_memory_logger, "CPU");
        handshake_servidor(*socket_cpu);
        log_info(kernel_memory_logger, "## CPU Conectada");

        pthread_t hilo;
        pthread_create(&hilo, NULL, atender_cpu, socket_cpu);
        pthread_detach(hilo);
    }
    return NULL;
}

void* atender_cpu(void* arg) {
    int socket = *(int *)arg;
    free(arg);

    while(1) {
        int cod_op = recibir_operacion(socket);
        switch(cod_op) {
            case FETCH_INSTRUCCION:
                atender_fetch(socket);
                break;
            case LEER_MEMORIA:
                atender_leer_mock(socket);
                break;
            case ESCRIBIR_MEMORIA:
                atender_escribir_mock(socket);
                break;
            case -1:
                log_error(kernel_memory_logger, "CPU desconectada");
                return NULL;
        }
    }
    return NULL;
}

Ya tenés atender_leer_mock y atender_escribir_mock de antes. Acá los tres juntos en kernelmemory_cpu.c:
c#include "kernelmemory_cpu.h"

void* aceptar_conexiones_cpu(void* arg) {
    while(1) {
        int *socket_cpu = malloc(sizeof(int));
        *socket_cpu = esperar_cliente(server_kernel_memory, kernel_memory_logger, "CPU");
        handshake_servidor(*socket_cpu);
        log_info(kernel_memory_logger, "## CPU Conectada");

        pthread_t hilo;
        pthread_create(&hilo, NULL, atender_cpu, socket_cpu);
        pthread_detach(hilo);
    }
    return NULL;
}

void* atender_cpu(void* arg) {
    int socket = *(int *)arg;
    free(arg);

    while(1) {
        int cod_op = recibir_operacion(socket);
        switch(cod_op) {
            case FETCH_INSTRUCCION:
                atender_fetch(socket);
                break;
            case LEER_MEMORIA:
                atender_leer_mock(socket);
                break;
            case ESCRIBIR_MEMORIA:
                atender_escribir_mock(socket);
                break;
            case -1:
                log_error(kernel_memory_logger, "CPU desconectada");
                return NULL;
            default:
                log_warning(kernel_memory_logger, "Operacion desconocida: %d", cod_op);
                break;
        }
    }
    return NULL;
}

void atender_fetch(int socket) {
    uint32_t pid, pc;
    recv(socket, &pid, sizeof(uint32_t), MSG_WAITALL);
    recv(socket, &pc, sizeof(uint32_t), MSG_WAITALL);

    char path[512];
    snprintf(path, sizeof(path), "%s/%d.txt", SCRIPTS_BASEPATH, pid);

    FILE *archivo = fopen(path, "r");
    if (archivo == NULL) {
        log_error(kernel_memory_logger, "No se pudo abrir archivo: %s", path);
        uint32_t tamanio = 0;
        send(socket, &tamanio, sizeof(uint32_t), 0);
        return;
    }

    char linea[256];
    uint32_t linea_actual = 0;
    char *instruccion = NULL;

    while (fgets(linea, sizeof(linea), archivo)) {
        if (linea_actual == pc) {
            linea[strcspn(linea, "\n")] = '\0';
            instruccion = linea;
            break;
        }
        linea_actual++;
    }
    fclose(archivo);

    if (instruccion == NULL) {
        log_error(kernel_memory_logger, "PC %d fuera de rango en PID %d", pc, pid);
        uint32_t tamanio = 0;
        send(socket, &tamanio, sizeof(uint32_t), 0);
        return;
    }

    usleep(INSTRUCTION_DELAY * 1000);

    log_info(kernel_memory_logger, "## PID: %d - Obtener instrucción: %d - Instrucción: %s", pid, pc, instruccion);

    uint32_t tamanio = strlen(instruccion) + 1;
    send(socket, &tamanio, sizeof(uint32_t), 0);
    send(socket, instruccion, tamanio, 0);
}

void atender_leer_mock(int socket) {
    uint32_t direccion, tamanio;
    recv(socket, &direccion, sizeof(uint32_t), MSG_WAITALL);
    recv(socket, &tamanio, sizeof(uint32_t), MSG_WAITALL);

    uint8_t ok = 1;
    send(socket, &ok, sizeof(uint8_t), 0);
}

void atender_escribir_mock(int socket) {
    uint32_t direccion, tamanio;
    recv(socket, &direccion, sizeof(uint32_t), MSG_WAITALL);
    recv(socket, &tamanio, sizeof(uint32_t), MSG_WAITALL);

    uint8_t ok = 1;
    send(socket, &ok, sizeof(uint8_t), 0);
}