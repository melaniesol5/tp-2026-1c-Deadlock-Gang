#include "kernelmemory.h"

int main(int argc, char *argv[])
{
     if (argc < 2) {
        fprintf(stderr, "Uso: %s [archivo_config]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    inicializar_kernelmemory(argv[1]);

    // Levanta servidor y espera conexiones
    server_kernel_memory = iniciar_servidor(PUERTO_ESCUCHA, kernel_memory_logger, "Kernel Memory escuchando");
    log_info(kernel_memory_logger, "## Kernel Memory: servidor iniciado");

<<<<<<< HEAD
   pthread_t hilo_scheduler;
    pthread_create(&hilo_scheduler, NULL, aceptar_conexion_scheduler, NULL);
    pthread_detach(hilo_scheduler);

    pthread_t hilo_cpus;
    pthread_create(&hilo_cpus, NULL, aceptar_conexiones_cpu, NULL);
    pthread_detach(hilo_cpus);

    pthread_t hilo_memory_sticks;
    pthread_create(&hilo_memory_sticks, NULL, aceptar_conexiones_memory_stick, NULL);
    pthread_detach(hilo_memory_sticks);

    pthread_t hilo_swap;
    pthread_create(&hilo_swap, NULL, aceptar_conexion_swap, NULL);
    pthread_join(hilo_swap, NULL);
    
=======
    // Esperar conexión del Scheduler
    int *socket_scheduler = malloc(sizeof(int));
    *socket_scheduler = esperar_cliente(server_kernel_memory, kernel_memory_logger, "Kernel Scheduler");
    log_info(kernel_memory_logger, "## Kernel Scheduler Conectado - FD del socket: %d", *socket_scheduler);

    free(socket_scheduler);
>>>>>>> feature/config-kernel
    return 0;
}
