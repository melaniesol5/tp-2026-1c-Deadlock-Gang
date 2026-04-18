#include "inicializar_swap.h"

void inicializar_swap()
{
    inicializar_logs();
    inicializar_config();
}

void inicializar_logs()
{
    swap_logger = log_create("swap.log", "CL_LOG", true, LOG_LEVEL_INFO);
    swap_debug_logger = log_create("swap.log", "CL_LOG", true, LOG_LEVEL_DEBUG);
}

void inicializar_config()
{
    swap_config = config_create("./src/config/swap.config");
    LOG_LEVEL = config_get_string_value(swap_config, "LOG_LEVEL");
    SWAP_FILE_PATH = config_get_string_value(swap_config, "SWAP_FILE_PATH");
    SWAP_FILE_SIZE = config_get_int_value(swap_config, "SWAP_FILE_SIZE");
    BLOCK_SIZE = config_get_int_value(swap_config, "BLOCK_SIZE");
}