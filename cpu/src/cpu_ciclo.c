#include "cpu_ciclo.h"

char *fetch(uint32_t pid, uint32_t pc) {
    // mandar cod_op
    int cod = FETCH_INSTRUCCION;
    send(socket_kernel_memory, &cod, sizeof(int), 0);
    send(socket_kernel_memory, &pid, sizeof(uint32_t), 0);
    send(socket_kernel_memory, &pc, sizeof(uint32_t), 0);

    // recibir instrucción
    uint32_t tamanio;
    recv(socket_kernel_memory, &tamanio, sizeof(uint32_t), MSG_WAITALL);
    
    if (tamanio == 0) {
        log_error(cpu_logger, "Error al obtener instrucción");
        return NULL;
    }

    char *instruccion = malloc(tamanio);
    recv(socket_kernel_memory, instruccion, tamanio, MSG_WAITALL);

    log_info(cpu_logger, "## PID: %d - FETCH - Program Counter: %d", pid, pc);
    return instruccion;
}

char **decode(char *instruccion) {
    return string_split(instruccion, " ");
}

void execute(char **tokens, t_contexto *ctx) {
    log_info(cpu_logger, "## PID: %d - Ejecutando: %s", ctx->pid, tokens[0]);

    if (strcmp(tokens[0], "NOOP") == 0) {
        // no hace nada

    } else if (strcmp(tokens[0], "SET") == 0) {
        // SET AX 6
        uint32_t valor = atoi(tokens[2]);
        if (strcmp(tokens[1], "AX") == 0) ctx->registros.AX = valor;
        else if (strcmp(tokens[1], "BX") == 0) ctx->registros.BX = valor;
        else if (strcmp(tokens[1], "CX") == 0) ctx->registros.CX = valor;
        else if (strcmp(tokens[1], "DX") == 0) ctx->registros.DX = valor;
        else if (strcmp(tokens[1], "EAX") == 0) ctx->registros.EAX = valor;
        else if (strcmp(tokens[1], "EBX") == 0) ctx->registros.EBX = valor;
        else if (strcmp(tokens[1], "ECX") == 0) ctx->registros.ECX = valor;
        else if (strcmp(tokens[1], "EDX") == 0) ctx->registros.EDX = valor;
        else if (strcmp(tokens[1], "PC") == 0) {
            ctx->registros.PC = valor;
            return; // no incrementar PC
        }

    } else if (strcmp(tokens[0], "SLEEP") == 0) {
        // syscall → mandar al scheduler
        uint32_t tiempo = atoi(tokens[1]);
        int cod = SLEEP_OP;
        send(socket_kernel_scheduler, &cod, sizeof(int), 0);
        send(socket_kernel_scheduler, &ctx->pid, sizeof(uint32_t), 0);
        send(socket_kernel_scheduler, &tiempo, sizeof(uint32_t), 0);

    } else if (strcmp(tokens[0], "EXIT") == 0) {
        int cod = PROCESO_FINALIZO;
        send(socket_kernel_scheduler, &cod, sizeof(int), 0);
        send(socket_kernel_scheduler, &ctx->pid, sizeof(uint32_t), 0);
    }

    ctx->registros.PC++;
}

bool check_interrupt(void) {
    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(socket_kernel_scheduler, &readfds);

    struct timeval timeout = {0, 0};
    return select(socket_kernel_scheduler + 1, &readfds, NULL, NULL, &timeout) > 0;
}

void ciclo_instruccion(t_contexto *ctx) {
    while (1) {
        // FETCH
        char *instruccion = fetch(ctx->pid, ctx->registros.PC);
        if (instruccion == NULL) break;

        // DECODE
        char **tokens = decode(instruccion);

        // EXECUTE
        execute(tokens, ctx);

        // CHECK INTERRUPT
        if (check_interrupt()) {
            log_info(cpu_logger, "## Interrupción recibida");
            free(instruccion);
            string_array_destroy(tokens);
            break;
        }

        free(instruccion);
        string_array_destroy(tokens);
    }
}