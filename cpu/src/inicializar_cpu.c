#include "inicializar_cpu.h"

void inicializar_cpu(char *archivo_config) {
     inicializar_logs();
    inicializar_config(archivo_config);
}

void inicializar_logs()
{
    cpu_logger       = log_create("cpu.log", "CPU_LOG", true, LOG_LEVEL_INFO);
    cpu_debug_logger = log_create("cpu_debug.log", "CPU_DBG", true, LOG_LEVEL_DEBUG);
}

void inicializar_config(char *archivo_config)
{
    cpu_config = config_create(archivo_config);
    LOG_LEVEL                = config_get_string_value(cpu_config, "LOG_LEVEL");
    IP_KERNEL_SCHEDULER      = config_get_string_value(cpu_config, "IP_KERNEL_SCHEDULER");
    PUERTO_KERNEL_SCHEDULER  = config_get_string_value(cpu_config, "PUERTO_KERNEL_SCHEDULER");
    PUERTO_KERNEL_INTERRUPT  = config_get_string_value(cpu_config, "PUERTO_KERNEL_INTERRUPT");
    IP_KERNEL_MEMORY         = config_get_string_value(cpu_config, "IP_KERNEL_MEMORY");
    PUERTO_KERNEL_MEMORY     = config_get_string_value(cpu_config, "PUERTO_KERNEL_MEMORY");
}
