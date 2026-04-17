#ifndef KERNELSCHEDULER_H
#define KERNELSCHEDULER_H

#include "inicializar_kernelscheduler.h"

// variables globales
extern t_config* kernelscheduler_config;
extern t_log* kernelscheduler_logger;
extern t_log* kernelscheduler_debug_logger;
extern char* LOG_LEVEL;
extern char* PLANIFICATION_ALGORITHM;
extern char* QUEUES_ALGORITHMS;
extern char* RR_QUANTUM;
extern char* QUEUE_PREEMPTION;
extern char* SUSPENSION_TIMEOUT;
extern char* IP_KERNEL_MEMORY;
extern char* PUERTO_KERNEL_MEMORY;
extern char* PUERTO_ESCUCHA;

extern int socket_kernel_memory;
#endif