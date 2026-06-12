#ifndef KERNELMEMORY_H
#define KERNELMEMORY_H

#include "kernelmemory_gestor.h"
#include "inicializar_kernelmemory.h"
#include <pthread.h>              
#include "kernelmemory_swap.h"
#include "kernelmemory_cpu.h"   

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
void* aceptar_conexion_scheduler(void* arg);
void* aceptar_conexiones_cpu(void* arg);
void* aceptar_conexiones_memory_stick(void* arg);
void* atender_memory_stick(void* arg);
void* aceptar_conexion_swap(void* arg);

#endif
