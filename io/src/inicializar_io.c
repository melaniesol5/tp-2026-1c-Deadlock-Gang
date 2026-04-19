#include "inicializar_io.h"

void inicializar_io(char *archivo_config)
{
    inicializar_logs();
    inicializar_config(archivo_config);
}

void inicializar_logs()
{
    io_logger = log_create("io.log", "CL_LOG", true, LOG_LEVEL_INFO);
    io_debug_logger = log_create("io.log", "CL_LOG", true, LOG_LEVEL_DEBUG);
}

void inicializar_config(char *archivo_config)
{
    io_config = config_create(archivo_config);
    LOG_LEVEL = config_get_string_value(io_config, "LOG_LEVEL");
    IP_KERNEL_SCHEDULER = config_get_string_value(io_config, "IP_KERNEL_SCHEDULER");
    PUERTO_KERNEL_SCHEDULER = config_get_string_value(io_config, "PUERTO_KERNEL_SCHEDULER");
}