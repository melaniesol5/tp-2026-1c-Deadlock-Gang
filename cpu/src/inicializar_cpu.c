#include "inicializar_cpu.h"

char* LOG_LEVEL; 

void inicializar_cpu(char* path) {
    cpu_config = config_create(path);
    if (cpu_config == NULL) {
        perror("No se encontró el archivo de configuración");
        exit(EXIT_FAILURE);
    }

    LOG_LEVEL = strdup(config_get_string_value(cpu_config, "LOG_LEVEL"));
    
    cpu_logger = log_create("cpu.log", "CPU_MAIN", true, log_level_from_string(LOG_LEVEL));
    cpu_debug_logger = log_create("cpu_debug.log", "CPU_DEBUG", true, log_level_from_string("DEBUG"));
}
