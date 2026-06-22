#include "kernelscheduler.h"

static void iniciar_proceso_inicial(char *path) {
    // Notificar a Kernel Memory el nuevo proceso (fire-and-forget por ahora)
    uint32_t pid = 0;
    uint32_t len = (uint32_t)strlen(path) + 1;
    t_paquete *pkt = crear_paquete();
    pkt->codigo_operacion = CREAR_PROCESO;
    agregar_a_paquete(pkt, &pid, sizeof(uint32_t));
    agregar_a_paquete(pkt, &len, sizeof(uint32_t));
    agregar_a_paquete(pkt, path, (int)len);
    enviar_paquete(pkt, socket_kernel_memory);
    eliminar_paquete(pkt);
    log_info(kernelscheduler_logger, "## Proceso inicial enviado a Kernel Memory (path: %s)", path);

    // Crear PCB con PID 0
    t_pcb *pcb = malloc(sizeof(t_pcb));
    memset(pcb, 0, sizeof(t_pcb));
    pcb->pid       = 0;
    pcb->estado    = NEW;
    pcb->nivel_cmn = 0;

    agregar_pcb_a_cola(cola_new, &mutex_new, pcb, NEW);
    sem_post(&sem_new);
    log_info(kernelscheduler_logger, "## (0) Proceso inicial encolado en NEW");
}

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
    handshake_cliente(socket_kernel_memory, kernelscheduler_logger, MOD_KERNEL_SCHEDULER);
    log_info(kernelscheduler_logger, "## Conectado a Kernel Memory");

    // Arrancar hilos de planificación ANTES de aceptar conexiones
    planificar();
    iniciar_proceso_inicial(path_proceso_inicial);

    server_kernel_scheduler = iniciar_servidor(PUERTO_ESCUCHA,      kernelscheduler_logger, "KS dispatch escuchando");
    server_interrupt        = iniciar_servidor(PUERTO_INTERRUPCION, kernelscheduler_logger, "KS interrupt escuchando");

    pthread_t hilo_aceptar, hilo_interrupt;
    pthread_create(&hilo_aceptar,   NULL, aceptar_conexion_io,      NULL);
    pthread_create(&hilo_interrupt,  NULL, aceptar_interrupt_cpu,    NULL);
    pthread_detach(hilo_interrupt);
    pthread_join(hilo_aceptar, NULL);

    return 0;
}