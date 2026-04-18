#ifndef KERNELMEMORY_H
#define KERNELMEMORY_H

#include "kernelmemory_gestor.h"
#include "inicializar_kernelmemory.h"

t_log* kernel_memory_debug_logger;
t_log* kernel_memory_logger;
t_config* kernel_memory_config;


char* LOG_LEVEL;
int SEGMENT_MAX_SIZE;
char* ALLOCATION_STRATEGY;
int INSTRUCTION_DELAY;
int COMPACTION_DELAY;
char* SCRIPTS_BASEPATH;
char* PUERTO_ESCUCHA;

int server_kernel_memory;


#endif
