#include "cpu.h"

// Función para limpiar todo antes de salir
void terminar_programa() {
    log_destroy(cpu_logger);
    log_destroy(cpu_debug_logger);
    config_destroy(cpu_config);
}

// void* hilo_conexion_cliente(void* args) {
//     t_conexion_args* datos = (t_conexion_args*) args;
//     log_info(cpu_logger, "Intentando conectar con %s...", datos->nombre_modulo);

//     datos->socket_resultado = crear_conexion(datos->ip, datos->puerto);

//     if (datos->socket_resultado == -1) {
//         log_error(cpu_logger, "Error al conectar con %s", datos->nombre_modulo);
//         terminar_programa();
//         exit(EXIT_FAILURE);
//     }
    
//     handshake_cliente(datos->socket_resultado, cpu_logger);
//     log_info(cpu_logger, "Conexión exitosa con %s (Socket: %d)", datos->nombre_modulo, datos->socket_resultado);

//     return NULL;
// }

int main(int argc, char* argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Uso: %s [archivo_config] [tipo]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    inicializar_cpu(argv[1]);
    char *tipo = argv[2];
    // char* path_config = (argc > 1) ? argv[1] : "./src/config/cpu.config";
    // inicializar_cpu(path_config);

    // Conectar al Kernel Scheduler
    socket_kernel_scheduler = crear_conexion(IP_KERNEL_SCHEDULER, PUERTO_KERNEL_SCHEDULER);
    handshake_cliente(socket_kernel_scheduler, cpu_logger);
    log_info(cpu_logger, "## Conectado a Kernel Scheduler");

    // Conectar al Kernel Memory
    socket_kernel_memory = crear_conexion(IP_KERNEL_MEMORY, PUERTO_KERNEL_MEMORY);
    handshake_cliente(socket_kernel_memory, cpu_logger);
    log_info(cpu_logger, "## Conectado a Kernel Memory");


    // // Conexión al KERNEL_SCHEDULER
    // args_kernel.nombre_modulo = "KERNEL_SCHEDULER";
    // args_kernel.ip = config_get_string_value(cpu_config, "IP_KERNEL_SCHEDULER");
    // args_kernel.puerto = config_get_string_value(cpu_config, "PUERTO_KERNEL_SCHEDULER");
    // hilo_conexion_cliente(&args_kernel);
    // socket_kernel_scheduler = args_kernel.socket_resultado;

    // // Conexión a KERNEL_MEMORY
    // args_memoria.nombre_modulo = "KERNEL_MEMORY";
    // args_memoria.ip = config_get_string_value(cpu_config, "IP_KERNEL_MEMORY");
    // args_memoria.puerto = config_get_string_value(cpu_config, "PUERTO_KERNEL_MEMORY");
    // hilo_conexion_cliente(&args_memoria);
    // socket_kernel_memory = args_memoria.socket_resultado;

    // log_info(cpu_logger, "CPU lista para trabajar.");

    while (1) { 
        uint32_t pid;
        recv(socket_kernel_scheduler, &pid, sizeof(uint32_t), MSG_WAITALL);

        int cod = FETCH_INSTRUCCION;
        send(socket_kernel_memory, &cod, sizeof(int), 0);
        send(socket_kernel_memory, &pid, sizeof(uint32_t), 0);

         uint32_t pc = 0;
        send(socket_kernel_memory, &pc, sizeof(uint32_t), 0);
    
        // 3. recibir instrucción
        uint32_t tamanio;
        recv(socket_kernel_memory, &tamanio, sizeof(uint32_t), MSG_WAITALL);
        char *instruccion = malloc(tamanio);
        recv(socket_kernel_memory, instruccion, tamanio, MSG_WAITALL);
        
        log_info(cpu_logger, "## PID: %d - FETCH - Program Counter: %d", pid, pc);
        
        free(instruccion);
        break;
    }

    terminar_programa();
    return 0;
}
