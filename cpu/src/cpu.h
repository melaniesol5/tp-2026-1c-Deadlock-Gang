#ifndef CPU_H
#define CPU_H

#include "cpu_gestor.h"
#include "inicializar_cpu.h"

// variables globales
t_config* cpu_config;
t_log* cpu_logger;
t_log* cpu_debug_logger;

char* LOG_LEVEL;
char* IP_KERNEL_SCHEDULER;
char* PUERTO_KERNEL_SCHEDULER;
char* IP_KERNEL_MEMORY;
char* PUERTO_KERNEL_MEMORY;

int socket_kernel_scheduler;
int socket_kernel_memory;

#endif