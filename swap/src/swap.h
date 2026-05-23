#ifndef SWAP_H
#define SWAP_H

#include "swap_gestor.h" 
#include "inicializar_swap.h"

t_config* swap_config;
t_log*    swap_logger;
t_log*    swap_debug_logger;

char* LOG_LEVEL;
char* SWAP_FILE_PATH;
int   SWAP_FILE_SIZE;
int   BLOCK_SIZE;
char* KERNEL_MEMORY_IP;
char* KERNEL_MEMORY_PORT;

int socket_kernel_memory;

#endif