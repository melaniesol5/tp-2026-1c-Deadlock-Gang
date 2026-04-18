#ifndef SWAP_GESTOR_H
#define SWAP_GESTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <commons/string.h>
#include <commons/log.h>
#include <commons/config.h>
#include <utils/utils.h>

//OP CODES
#define OP_ESCRITURA_BLOQUE 1
#define OP_LECTURA_BLOQUE 2

// archivos de configuracion
extern char* LOG_LEVEL;
extern char* SWAP_FILE_PATH;
extern int SWAP_FILE_SIZE;
extern int BLOCK_SIZE;
extern char* KERNEL_MEMORY_IP;
extern char* KERNEL_MEMORY_PORT;

// sockets
extern int socket_kernel_memory;

// Loggers
extern t_config* swap_config;
extern t_log* swap_logger;
extern t_log* swap_debug_logger;

#endif