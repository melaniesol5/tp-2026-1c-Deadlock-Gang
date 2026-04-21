#include "kernelmemory.h"


 void *aceptar_conexion_scheduler(void *arg)
{
    int socket_scheduler = esperar_cliente(server_kernel_memory, kernel_memory_logger, "Kernel Scheduler");
    handshake_servidor(socket_scheduler);
    log_info(kernel_memory_logger, "## Kernel Scheduler conectado");
    return NULL;
}

void* aceptar_conexiones_cpu(void* arg) { return NULL; }

void* atender_memory_stick(void* arg)
{
    int socket_ms = *(int*)arg;
    free(arg);

    (void)socket_ms;
    //leer,escribir
    return NULL;
}


void* aceptar_conexiones_memory_stick(void* arg) 
{
    {
        while (1)
        {
        int *socket_cliente_ms = malloc(sizeof(int));
        *socket_cliente_ms = esperar_cliente(server_kernel_memory, kernel_memory_logger, "memory stick");
        handshake_servidor(*socket_cliente_ms);

        pthread_t hilo_ms;
        pthread_create(&hilo_ms, NULL, atender_memory_stick, socket_cliente_ms);
        pthread_detach(hilo_ms);
        }
        
    }
    return NULL; 
}

void* atender_swap(void* arg) { return NULL; }

void* aceptar_conexion_swap(void* arg)
{
    while (1)
    {
        int *socket_cliente_swap = malloc(sizeof(int));
        *socket_cliente_swap = esperar_cliente(server_kernel_memory, kernel_memory_logger, "swap");
        handshake_servidor(*socket_cliente_swap);

        pthread_t hilo_swap;
        pthread_create(&hilo_swap, NULL, atender_swap, socket_cliente_swap);
        pthread_detach(hilo_swap);
    }
    return NULL;

}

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
    
   
}
