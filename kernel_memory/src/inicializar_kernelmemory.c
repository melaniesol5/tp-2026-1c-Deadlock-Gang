#include "inicializar_kernelmemory.h"

void inicializar_kernelmemory()
{
    inicializar_logs();
    inicializar_config();
}

void inicializar_logs()
{
    kernel_memory_logger= log_create("kernelmemory.log", "CL_LOG", true, LOG_LEVEL_INFO);
    kernel_memory_debug_logger = log_create("kernelmemory.log", "CL_LOG", true, LOG_LEVEL_DEBUG);
}

void inicializar_config()
{
    kernel_memory_config = config_create("./src/config/kernelmemory.config");
    log_lvl = config_get_string_value(kernel_memory_config, "LOG_LEVEL");
    SEGMENT_MAX_SIZE = config_get_int_value(kernel_memory_config, "SEGMENT_MAX_SIZE");
    ALLOCATION_STRATEGY = config_get_string_value(kernel_memory_config_config, "ALLOCATION_STRATEGY");
    INSTRUCTION_DELAY = config_get_int_value(kernel_memory_config, "INSTRUCTION_DELAY");
    COMPACTION_DELAY = config_get_int_value(kernel_memory_config, "COMPACTION_DELAY");
    SCRIPTS_BASEPATH = config_get_string_value(kernel_memory_config, "SCRIPTS_BASEPATH");
}
