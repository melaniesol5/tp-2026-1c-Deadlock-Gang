#ifndef KERNELMEMORY_H
#define KERNELMEMORY_H

#include "kernelmemory_gestor.h"
#include "inicializar_kernelmemory.h"
#include <pthread.h>              
#include "kernelmemory_swap.h"   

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
int SWAP_BLOCK_SIZE;

int server_kernel_memory;

t_list          *procesos_en_memoria;
pthread_mutex_t  mutex_procesos;
void *aceptar_conexiones(void *arg);
void *atender_scheduler(void *arg);
void *atender_cpu(void *arg);
void *atender_memory_stick(void *arg);

#endif
