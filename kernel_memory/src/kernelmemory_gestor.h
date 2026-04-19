#ifndef KERNELMEMORY_GESTOR_H
#define KERNELMEMORY_GESTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <commons/string.h>
#include <commons/log.h>
#include <commons/config.h>
#include <pthread.h>
#include <utils/utils.h>

extern t_log* kernel_memory_debug_logger;
extern t_log* kernel_memory_logger;
extern t_config* kernel_memory_config;

//  OP codes SWAP
#define OP_ESCRITURA_BLOQUE 1
#define OP_LECTURA_BLOQUE 2

extern char* LOG_LEVEL;
extern int SEGMENT_MAX_SIZE;
extern char* ALLOCATION_STRATEGY;
extern int INSTRUCTION_DELAY;
extern int COMPACTION_DELAY;
extern char* SCRIPTS_BASEPATH;
extern char* PUERTO_ESCUCHA;
extern int SWAP_BLOCK_SIZE;

extern int socket_kernel_memory;
extern int server_kernel_memory;

#endif
