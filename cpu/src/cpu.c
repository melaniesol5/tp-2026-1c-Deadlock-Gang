#include <sys/select.h>
#include "cpu.h"

typedef struct {
    uint32_t pid;
    uint32_t PC, AX, BX, CX, DX, SI, DI;
    int      nivel_cmn;
} t_contexto_cpu;

void terminar_programa(void) {
    log_destroy(cpu_logger);
    log_destroy(cpu_debug_logger);
    config_destroy(cpu_config);
}

// Chequeo no-bloqueante de interrupción en el canal exclusivo de interrupciones.
// Retorna true solo si llega INTERRUPCION.
// Si el socket se cierra (scheduler caído), loggea y termina el proceso.
static bool hay_interrupcion_pendiente(void) {
    struct timeval tv = {0, 0};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(socket_kernel_interrupt, &fds);

    if (select(socket_kernel_interrupt + 1, &fds, NULL, NULL, &tv) > 0) {
        int cod = recibir_operacion(socket_kernel_interrupt);
        if (cod <= 0) {
            log_error(cpu_logger, "Conexión perdida con el Kernel (canal interrupt)");
            terminar_programa();
            exit(EXIT_FAILURE);
        }
        return (cod == INTERRUPCION);
    }
    return false;
}

static char *fetch_instruccion(uint32_t pid, uint32_t pc) {
    t_paquete *pkt = crear_paquete();
    pkt->codigo_operacion = FETCH_INSTR;
    agregar_a_paquete(pkt, &pid, sizeof(uint32_t));
    agregar_a_paquete(pkt, &pc,  sizeof(uint32_t));
    enviar_paquete(pkt, socket_kernel_memory);
    eliminar_paquete(pkt);

    int cod = recibir_operacion(socket_kernel_memory);
    if (cod != RTA_FETCH_INSTR) {
        log_error(cpu_logger, "Respuesta inesperada de Memory al Fetch: %d", cod);
        return NULL;
    }
    int size;
    char *buf = (char *)recibir_buffer(&size, socket_kernel_memory);
    if (!buf) return NULL;
    buf = realloc(buf, size + 1);
    buf[size] = '\0';
    return buf;
}

static void ejecutar_set(t_contexto_cpu *ctx, const char *reg, uint32_t valor) {
    if      (strcmp(reg, "AX") == 0) ctx->AX = valor;
    else if (strcmp(reg, "BX") == 0) ctx->BX = valor;
    else if (strcmp(reg, "CX") == 0) ctx->CX = valor;
    else if (strcmp(reg, "DX") == 0) ctx->DX = valor;
    else if (strcmp(reg, "SI") == 0) ctx->SI = valor;
    else if (strcmp(reg, "DI") == 0) ctx->DI = valor;
    else log_warning(cpu_logger, "SET: registro desconocido '%s'", reg);
}

// Envía el contexto completo al scheduler por el canal dispatch (raw, sin wrapper de paquete)
static void enviar_contexto(t_cod_op cod, t_contexto_cpu *ctx) {
    int c = (int)cod;
    send(socket_kernel_scheduler, &c,           sizeof(int),      0);
    send(socket_kernel_scheduler, &ctx->pid,    sizeof(uint32_t), 0);
    send(socket_kernel_scheduler, &ctx->PC,     sizeof(uint32_t), 0);
    send(socket_kernel_scheduler, &ctx->AX,     sizeof(uint32_t), 0);
    send(socket_kernel_scheduler, &ctx->BX,     sizeof(uint32_t), 0);
    send(socket_kernel_scheduler, &ctx->CX,     sizeof(uint32_t), 0);
    send(socket_kernel_scheduler, &ctx->DX,     sizeof(uint32_t), 0);
    send(socket_kernel_scheduler, &ctx->SI,     sizeof(uint32_t), 0);
    send(socket_kernel_scheduler, &ctx->DI,     sizeof(uint32_t), 0);
    send(socket_kernel_scheduler, &ctx->nivel_cmn, sizeof(int),   0);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s [archivo_config]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    inicializar_cpu(argv[1]);

    // Canal dispatch → Kernel Scheduler
    socket_kernel_scheduler = crear_conexion(IP_KERNEL_SCHEDULER, PUERTO_KERNEL_SCHEDULER);
    if (socket_kernel_scheduler == -1) {
        log_error(cpu_logger, "No se pudo conectar con Kernel Scheduler (dispatch)");
        terminar_programa(); exit(EXIT_FAILURE);
    }
    handshake_cliente(socket_kernel_scheduler, cpu_logger, MOD_CPU);
    log_info(cpu_logger, "## Conectado a Kernel Scheduler (dispatch)");

    // Enviar cpu_id = PID del proceso
    uint32_t cpu_id = (uint32_t)getpid();
    send(socket_kernel_scheduler, &cpu_id, sizeof(uint32_t), 0);

    // Canal interrupt → Kernel Scheduler
    socket_kernel_interrupt = crear_conexion(IP_KERNEL_SCHEDULER, PUERTO_KERNEL_INTERRUPT);
    if (socket_kernel_interrupt == -1) {
        log_error(cpu_logger, "No se pudo conectar con Kernel Scheduler (interrupt)");
        terminar_programa(); exit(EXIT_FAILURE);
    }
    handshake_cliente(socket_kernel_interrupt, cpu_logger, MOD_CPU);
    log_info(cpu_logger, "## Conectado a Kernel Scheduler (interrupt)");

    send(socket_kernel_interrupt, &cpu_id, sizeof(uint32_t), 0);

    // Canal → Kernel Memory
    socket_kernel_memory = crear_conexion(IP_KERNEL_MEMORY, PUERTO_KERNEL_MEMORY);
    if (socket_kernel_memory == -1) {
        log_error(cpu_logger, "No se pudo conectar con Kernel Memory");
        terminar_programa(); exit(EXIT_FAILURE);
    }
    handshake_cliente(socket_kernel_memory, cpu_logger, MOD_CPU);
    log_info(cpu_logger, "## Conectado a Kernel Memory");

    // Ciclo principal: esperar dispatch y ejecutar instrucciones
    while (1) {
        int cod_op = recibir_operacion(socket_kernel_scheduler);
        if (cod_op <= 0) {
            log_error(cpu_logger, "Conexión perdida con el Kernel (canal dispatch)");
            break;
        }
        if (cod_op != DESPACHAR_PCB) {
            log_warning(cpu_logger, "Código inesperado esperando dispatch: %d", cod_op);
            continue;
        }

        // Recibir contexto del PCB
        t_contexto_cpu ctx;
        recv(socket_kernel_scheduler, &ctx.pid,       sizeof(uint32_t), MSG_WAITALL);
        recv(socket_kernel_scheduler, &ctx.PC,        sizeof(uint32_t), MSG_WAITALL);
        recv(socket_kernel_scheduler, &ctx.AX,        sizeof(uint32_t), MSG_WAITALL);
        recv(socket_kernel_scheduler, &ctx.BX,        sizeof(uint32_t), MSG_WAITALL);
        recv(socket_kernel_scheduler, &ctx.CX,        sizeof(uint32_t), MSG_WAITALL);
        recv(socket_kernel_scheduler, &ctx.DX,        sizeof(uint32_t), MSG_WAITALL);
        recv(socket_kernel_scheduler, &ctx.SI,        sizeof(uint32_t), MSG_WAITALL);
        recv(socket_kernel_scheduler, &ctx.DI,        sizeof(uint32_t), MSG_WAITALL);
        recv(socket_kernel_scheduler, &ctx.nivel_cmn, sizeof(int),      MSG_WAITALL);

        log_info(cpu_logger, "## (%d) PCB recibido - PC=%d nivel=%d", ctx.pid, ctx.PC, ctx.nivel_cmn);

        // Ciclo de instrucción
        bool terminado = false;
        while (!terminado) {

            // Chequear interrupción ANTES del Fetch (canal interrupt exclusivo)
            if (hay_interrupcion_pendiente()) {
                log_info(cpu_logger, "## (%d) Interrupción recibida (PC=%d)", ctx.pid, ctx.PC);
                enviar_contexto(RTA_INTERRUPCION, &ctx);
                terminado = true;
                break;
            }

            // Fetch
            char *instruccion = fetch_instruccion(ctx.pid, ctx.PC);
            if (!instruccion) {
                log_error(cpu_logger, "## (%d) Error en Fetch PC=%d — terminando proceso", ctx.pid, ctx.PC);
                int cod = PROCESO_FINALIZO;
                send(socket_kernel_scheduler, &cod,      sizeof(int),      0);
                send(socket_kernel_scheduler, &ctx.pid,  sizeof(uint32_t), 0);
                terminado = true;
                break;
            }

            log_info(cpu_logger, "## (%d) [PC=%d] %s", ctx.pid, ctx.PC, instruccion);

            // Decode & Execute
            if (strncmp(instruccion, "EXIT", 4) == 0) {
                ctx.PC++;
                free(instruccion);
                int cod = PROCESO_FINALIZO;
                send(socket_kernel_scheduler, &cod,     sizeof(int),      0);
                send(socket_kernel_scheduler, &ctx.pid, sizeof(uint32_t), 0);
                log_info(cpu_logger, "## (%d) EXIT", ctx.pid);
                terminado = true;

            } else if (strncmp(instruccion, "SLEEP", 5) == 0) {
                uint32_t tiempo = (uint32_t)atoi(instruccion + 6);
                ctx.PC++;
                free(instruccion);

                int cod = SYSCALL_SLEEP;
                send(socket_kernel_scheduler, &cod,          sizeof(int),      0);
                send(socket_kernel_scheduler, &ctx.pid,      sizeof(uint32_t), 0);
                send(socket_kernel_scheduler, &tiempo,       sizeof(uint32_t), 0);
                send(socket_kernel_scheduler, &ctx.PC,       sizeof(uint32_t), 0);
                send(socket_kernel_scheduler, &ctx.AX,       sizeof(uint32_t), 0);
                send(socket_kernel_scheduler, &ctx.BX,       sizeof(uint32_t), 0);
                send(socket_kernel_scheduler, &ctx.CX,       sizeof(uint32_t), 0);
                send(socket_kernel_scheduler, &ctx.DX,       sizeof(uint32_t), 0);
                send(socket_kernel_scheduler, &ctx.SI,       sizeof(uint32_t), 0);
                send(socket_kernel_scheduler, &ctx.DI,       sizeof(uint32_t), 0);
                send(socket_kernel_scheduler, &ctx.nivel_cmn, sizeof(int),     0);
                log_info(cpu_logger, "## (%d) SLEEP %d ms", ctx.pid, tiempo);
                terminado = true;

            } else if (strncmp(instruccion, "SET", 3) == 0) {
                char reg[8] = {0};
                uint32_t valor = 0;
                sscanf(instruccion + 4, "%7s %u", reg, &valor);
                ejecutar_set(&ctx, reg, valor);
                ctx.PC++;
                free(instruccion);

            } else {
                log_warning(cpu_logger, "## (%d) Instrucción desconocida: '%s'", ctx.pid, instruccion);
                ctx.PC++;
                free(instruccion);
            }
        }
    }

    terminar_programa();
    return 0;
}
