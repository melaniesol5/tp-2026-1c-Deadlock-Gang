#include "inicializar_kernelscheduler.h"
#include "kernelscheduler_gestor.h" 

void inicializar_kernelscheduler(char *archivo_config)
{
    inicializar_logs();
    inicializar_config(archivo_config);
}

void inicializar_logs()
{
    kernelscheduler_logger = log_create("kernelscheduler.log", "CL_LOG", true, LOG_LEVEL_INFO);
    kernelscheduler_debug_logger = log_create("kernelscheduler.log", "CL_LOG", true, LOG_LEVEL_DEBUG);
}

void inicializar_config(char *archivo_config)
{
    kernelscheduler_config = config_create(archivo_config);
    LOG_LEVEL = config_get_string_value(kernelscheduler_config, "LOG_LEVEL");
    PLANIFICATION_ALGORITHM = config_get_string_value(kernelscheduler_config, "PLANIFICATION_ALGORITHM");
    QUEUES_ALGORITHMS = config_get_string_value(kernelscheduler_config, "QUEUES_ALGORITHMS");
    RR_QUANTUM = config_get_string_value(kernelscheduler_config, "RR_QUANTUM");
    QUEUE_PREEMPTION = config_get_string_value(kernelscheduler_config, "QUEUE_PREEMPTION");
    SUSPENSION_TIMEOUT = config_get_string_value(kernelscheduler_config, "SUSPENSION_TIMEOUT");
    IP_KERNEL_MEMORY = config_get_string_value(kernelscheduler_config, "IP_KERNEL_MEMORY");
    PUERTO_KERNEL_MEMORY = config_get_string_value(kernelscheduler_config, "PUERTO_KERNEL_MEMORY");
    PUERTO_ESCUCHA = config_get_string_value(kernelscheduler_config, "PUERTO_ESCUCHA");
}