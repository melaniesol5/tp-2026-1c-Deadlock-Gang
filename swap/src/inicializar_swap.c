#include <unistd.h>
#include "inicializar_swap.h"

void inicializar_swap(char *archivo_config)
{
    inicializar_logs();
    inicializar_config(archivo_config);
    inicializar_swap_file();
}

void inicializar_logs()
{
    swap_logger = log_create("swap.log", "CL_LOG", true, LOG_LEVEL_INFO);
    swap_debug_logger = log_create("swap.log", "CL_LOG", true, LOG_LEVEL_DEBUG);
}

void inicializar_config(char *archivo_config)
{
    swap_config = config_create("./src/config/swap.config");
    LOG_LEVEL = config_get_string_value(swap_config, "LOG_LEVEL");
    SWAP_FILE_PATH = config_get_string_value(swap_config, "SWAP_FILE_PATH");
    SWAP_FILE_SIZE = config_get_int_value(swap_config, "SWAP_FILE_SIZE");
    BLOCK_SIZE = config_get_int_value(swap_config, "BLOCK_SIZE");
    KERNEL_MEMORY_IP   = config_get_string_value(swap_config, "KERNEL_MEMORY_IP");
    KERNEL_MEMORY_PORT = config_get_string_value(swap_config, "KERNEL_MEMORY_PORT");
}

void inicializar_swap_file()
{
    FILE* f = fopen(SWAP_FILE_PATH, "ab");
    fclose(f);
    truncate(SWAP_FILE_PATH, SWAP_FILE_SIZE);
}