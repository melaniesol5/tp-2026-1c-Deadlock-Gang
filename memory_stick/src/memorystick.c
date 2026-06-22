#include "memorystick.h"

void* atender_cpu(void* arg) {
    int socket_cpu = *(int*)arg;
    free(arg); 
    
    (void)socket_cpu;
    
    // handshake + leer/escribir

    return NULL;
}

void* aceptar_conexiones_cpu(void* arg) {
    while (1) {
        int* socket_cliente_cpu = malloc(sizeof(int));
        *socket_cliente_cpu = esperar_cliente(server_memory_stick, memorystick_logger, "cpu");
        if (*socket_cliente_cpu == -1) { free(socket_cliente_cpu); continue; }

        int mod_id = handshake_servidor(*socket_cliente_cpu);
        if (mod_id != MOD_CPU) {
            log_error(memorystick_logger, "Handshake inválido o módulo desconocido");
            close(*socket_cliente_cpu); free(socket_cliente_cpu); continue;
        }

        pthread_t hilo_cpu;
        pthread_create(&hilo_cpu, NULL, atender_cpu, socket_cliente_cpu);
        pthread_detach(hilo_cpu);
    }
    return NULL;
}

int main(int argc, char* argv[])
{
    if (argc < 3) {
        printf("Error: Faltan parámetros.\n");
        printf("Uso correcto: ./memory_stick <archivo_config> <tamaño_en_bytes>\n");
        return EXIT_FAILURE;
    }

    inicializar_memorystick(argv[1]);

    int tamano_memoria = atoi(argv[2]);

    memoria_principal = malloc(tamano_memoria);
    if (memoria_principal == NULL) {
        log_error(memorystick_logger, "Fallo al reservar %d bytes de memoria.", tamano_memoria);
        return EXIT_FAILURE;
    }
    log_info(memorystick_logger, "Memoria de %d bytes reservada correctamente.", tamano_memoria);

    conexion_kernel_memory = crear_conexion(IP_KERNEL_MEMORY, PUERTO_KERNEL_MEMORY);
    if (conexion_kernel_memory != -1) {
        handshake_cliente(conexion_kernel_memory, memorystick_logger, MOD_MEMORY_STICK); 
        log_info(memorystick_logger, "## Conectado a Kernel Memory");
    } else {
        log_error(memorystick_logger, "No se pudo conectar a Kernel Memory.");
    }

    server_memory_stick = iniciar_servidor(PUERTO_ESCUCHA, memorystick_logger, "Memory Stick iniciado");
    (void)LOG_LEVEL; (void)MEMORY_DELAY; (void)memorystick_debug_logger;

    log_info(memorystick_logger, "Memory Stick escuchando peticiones de CPU en el puerto %s...", PUERTO_ESCUCHA);

    pthread_t hilo_cpus;
    pthread_create(&hilo_cpus, NULL, aceptar_conexiones_cpu, NULL);
    pthread_join(hilo_cpus, NULL);

    free(memoria_principal);
    log_destroy(memorystick_logger);
    config_destroy(memorystick_config);
    return 0;
}