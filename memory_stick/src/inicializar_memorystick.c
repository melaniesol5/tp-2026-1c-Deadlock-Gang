#include "inicializar_memorystick.h"

void inicializar_memorystick(char* archivo_config)
{
    inicializar_logs();
    inicializar_config(archivo_config);
}

void inicializar_logs()
{
    memorystick_logger = log_create("memorystick.log", "CL_LOG", true, LOG_LEVEL_INFO);
    memorystick_debug_logger = log_create("memorystick.log", "CL_LOG", true, LOG_LEVEL_DEBUG);
}

void inicializar_config(char* archivo_config)
{
    memorystick_config = config_create(archivo_config);
    LOG_LEVEL = config_get_string_value(memorystick_config, "LOG_LEVEL");
    MEMORY_DELAY = config_get_int_value(memorystick_config, "MEMORY_DELAY");
    PUERTO_ESCUCHA = config_get_string_value(memorystick_config, "PUERTO_ESCUCHA");
    IP_KERNEL_MEMORY = config_get_string_value(memorystick_config, "IP_KERNEL_MEMORY");
    PUERTO_KERNEL_MEMORY = config_get_string_value(memorystick_config, "PUERTO_KERNEL_MEMORY");
}