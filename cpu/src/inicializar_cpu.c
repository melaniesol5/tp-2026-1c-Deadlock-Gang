#include "inicializar_cpu.h"

char* LOG_LEVEL;

void inicializar_cpu()
{
    inicializar_logs();
    inicializar_config();
}

void inicializar_logs()
{
    cpu_logger = log_create("cpu.log", "CL_LOG", true, LOG_LEVEL_INFO);
    cpu_debug_logger = log_create("cpu.log", "CL_LOG", true, LOG_LEVEL_DEBUG);
}

void inicializar_config()
{
    cpu_config = config_create("./src/config/cpu.config");
    LOG_LEVEL = config_get_string_value(cpu_config, "LOG_LEVEL");
}
