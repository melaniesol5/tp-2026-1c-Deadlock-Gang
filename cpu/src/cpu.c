#include "cpu.h"
#include <pthread.h>

// Variables globales
int socket_kernel_scheduler;
int socket_kernel_memory;

// Función para limpiar todo antes de salir
void terminar_programa() {
    log_destroy(cpu_logger);
    log_destroy(cpu_debug_logger);
    config_destroy(cpu_config);
    free(LOG_LEVEL);
}

void* hilo_conexion_cliente(void* args) {
    t_conexion_args* datos = (t_conexion_args*) args;
    log_info(cpu_logger, "Intentando conectar con %s...", datos->nombre_modulo);

    datos->socket_resultado = crear_conexion(datos->ip, datos->puerto);

    if (datos->socket_resultado == -1) {
        log_error(cpu_logger, "Error al conectar con %s", datos->nombre_modulo);
        terminar_programa();
        exit(EXIT_FAILURE);
    }
    
    handshake_cliente(datos->socket_resultado, cpu_logger);
    log_info(cpu_logger, "Conexión exitosa con %s (Socket: %d)", datos->nombre_modulo, datos->socket_resultado);

    return NULL;
}

int main(int argc, char* argv[]) {
    char* path_config = (argc > 1) ? argv[1] : "./src/config/cpu.config";
    inicializar_cpu(path_config);

    t_conexion_args args_kernel, args_memoria;

    // Conexión al KERNEL_SCHEDULER
    args_kernel.nombre_modulo = "KERNEL_SCHEDULER";
    args_kernel.ip = config_get_string_value(cpu_config, "IP_KERNEL_SCHEDULER");
    args_kernel.puerto = config_get_string_value(cpu_config, "PUERTO_KERNEL_SCHEDULER");
    hilo_conexion_cliente(&args_kernel);
    socket_kernel_scheduler = args_kernel.socket_resultado;

    // Conexión a KERNEL_MEMORY
    args_memoria.nombre_modulo = "KERNEL_MEMORY";
    args_memoria.ip = config_get_string_value(cpu_config, "IP_KERNEL_MEMORY");
    args_memoria.puerto = config_get_string_value(cpu_config, "PUERTO_KERNEL_MEMORY");
    hilo_conexion_cliente(&args_memoria);
    socket_kernel_memory = args_memoria.socket_resultado;

    log_info(cpu_logger, "CPU lista para trabajar.");

    while (1) { 
        // instruccionees CPU
        break;
    }

    terminar_programa();
    return 0;
}
