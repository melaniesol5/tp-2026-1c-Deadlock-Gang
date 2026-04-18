#include "memorystick.h"

// Variables globales
char* LOG_LEVEL;
int MEMORY_DELAY;
char* PUERTO_ESCUCHA;
char* IP_KERNEL_MEMORY;
char* PUERTO_KERNEL_MEMORY;

t_config* memorystick_config;
t_log* memorystick_logger;
t_log* memorystick_debug_logger;

int server_master;
void* memoria_principal;
int conexion_kernel_memory;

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
        *socket_cliente_cpu = esperar_cliente(server_master, memorystick_logger, "cpu");
        handshake_servidor(*socket_cliente_cpu);

        pthread_t hilo_cpu;
        pthread_create(&hilo_cpu, NULL, atender_cpu, socket_cliente_cpu);
        pthread_detach(hilo_cpu);
    }
    return NULL;
}

int main(int argc, char* argv[])
{
    if (argc < 2) {
        printf("Error: Falta el parámetro de tamaño de memoria.\n");
        printf("Uso correcto: ./memory_stick <tamaño_en_bytes>\n");
        return EXIT_FAILURE;
    }
    
    int tamano_memoria = atoi(argv[1]);

    inicializar_memorystick();

    memoria_principal = malloc(tamano_memoria);
    if (memoria_principal == NULL) {
        log_error(memorystick_logger, "Fallo al reservar %d bytes de memoria.", tamano_memoria);
        return EXIT_FAILURE;
    }
    log_info(memorystick_logger, "Memoria de %d bytes reservada correctamente.", tamano_memoria);

    conexion_kernel_memory = crear_conexion(IP_KERNEL_MEMORY, PUERTO_KERNEL_MEMORY);
    if (conexion_kernel_memory != -1) {
        log_info(memorystick_logger, "## Conectado a Kernel Memory");
    } else {
        log_error(memorystick_logger, "No se pudo conectar a Kernel Memory. Revisa si está levantado.");
    }

    server_master = iniciar_servidor(PUERTO_ESCUCHA, memorystick_logger, "Memory Stick iniciado");
    // (Uso de variables globales para evitar warnings temporales si no se usan más abajo)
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
