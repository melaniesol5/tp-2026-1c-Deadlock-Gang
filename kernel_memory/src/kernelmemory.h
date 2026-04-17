#ifndef KERNELMEMORY_GESTOR_H
#define KERNELSCHEDULER_GESTOR_H

#include <commons/log.h>
#include <commons/config.h>
#include "inicializar_kernelmemory.h"

extern t_log* kernel_memory_debug_logger;
extern t_log* kernel_memory_logger;
extern t_config* kernel_memory_config;


extern char* log_lvl;
extern int SEGMENT_MAX_SIZE;
extern char* ALLOCATION_STRATEGY;
extern int INSTRUCTION_DELAY;
extern int COMPACTION_DELAY;
extern char* SCRIPTS_BASEPATH;
extern char* PUERTO_ESCUCHA;

int server_kernel_memory;


#endif
