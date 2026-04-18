#include "cpu.h"
#include <pthread.h>

//la función del hilo
void* hilo_conexion_cliente(void* args) {
    t_conexion_args* datos = (t_conexion_args*) args;
    
    log_info(cpu_logger, "Intentando conectar con %s en %s:%s", datos->nombre_modulo, datos->ip, datos->puerto);

    datos->socket_resultado = crear_conexion(datos->ip, datos->puerto);

    if (datos->socket_resultado == -1) {
        log_error(cpu_logger, "Error al conectar con el módulo %s", datos->nombre_modulo);
    } else {
        log_info(cpu_logger, "Conexión exitosa con %s (Socket: %d)", datos->nombre_modulo, datos->socket_resultado);
    }

    return NULL;
}

int main()
{
    inicializar_cpu();

    pthread_t hilos[3];
    t_conexion_args args[3];

    // Datos (revisar puertos...)
    char* nombres[] = {"KERNEL_SCHEDULER", "KERNEL_MEMORY", "MEMORY_STICK"};
    char* ips[] = {"127.0.0.1", "127.0.0.1", "127.0.0.1"}; 
    char* puertos[] = {"8001", "8002", "8003"}; 

    for (int i = 0; i < 3; i++) {
        args[i].nombre_modulo = nombres[i];
        args[i].ip = ips[i];
        args[i].puerto = puertos[i];

        pthread_create(&hilos[i], NULL, hilo_conexion_cliente, &args[i]);
    }

    // Esperar a que los 3 hilos conecten
    for (int i = 0; i < 3; i++) {
        pthread_join(hilos[i], NULL);
    }
    

    log_info(cpu_logger, "CPU lista para trabajar.");

    while (true)
    {
        // Aquí iría la lógica principal de la CPU
    }

    return 0;
}
