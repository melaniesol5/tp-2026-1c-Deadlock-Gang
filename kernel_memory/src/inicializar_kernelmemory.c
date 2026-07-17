#include "inicializar_kernelmemory.h"
#include "kernelmemory_gestor.h" 

void inicializar_kernelmemory(char *archivo_config)
{
    inicializar_logs();
    inicializar_config(archivo_config);
    procesos_en_memoria = list_create();
    pthread_mutex_init(&mutex_procesos, NULL);
}

void inicializar_logs()
{
    kernel_memory_logger= log_create("kernelmemory.log", "CL_LOG", true, LOG_LEVEL_INFO);
    kernel_memory_debug_logger = log_create("kernelmemory.log", "CL_LOG", true, LOG_LEVEL_DEBUG);
}

void inicializar_config(char *archivo_config)
{
    kernel_memory_config = config_create(archivo_config);
    LOG_LEVEL = config_get_string_value(kernel_memory_config, "LOG_LEVEL");
    SEGMENT_MAX_SIZE = config_get_int_value(kernel_memory_config, "SEGMENT_MAX_SIZE");
    ALLOCATION_STRATEGY = config_get_string_value(kernel_memory_config, "ALLOCATION_STRATEGY");
    INSTRUCTION_DELAY = config_get_int_value(kernel_memory_config, "INSTRUCTION_DELAY");
    COMPACTION_DELAY = config_get_int_value(kernel_memory_config, "COMPACTION_DELAY");
    SCRIPTS_BASEPATH = config_get_string_value(kernel_memory_config, "SCRIPTS_BASEPATH");
    PUERTO_ESCUCHA = config_get_string_value(kernel_memory_config, "PUERTO_ESCUCHA");
}
