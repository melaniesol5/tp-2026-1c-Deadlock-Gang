#ifndef KERNELSCHEDULER_H
#define KERNELSCHEDULER_H

#include "kernelscheduler_gestor.h"
#include "inicializar_kernelscheduler.h"
#include "kernelscheduler_io.h"

// variables globales
t_config* kernelscheduler_config;
t_log* kernelscheduler_logger;
t_log* kernelscheduler_debug_logger;
char* LOG_LEVEL;
char* PLANIFICATION_ALGORITHM;
char* QUEUES_ALGORITHMS;
char* RR_QUANTUM;
char* QUEUE_PREEMPTION;
char* SUSPENSION_TIMEOUT;
char* IP_KERNEL_MEMORY;
char* PUERTO_KERNEL_MEMORY;
char* PUERTO_ESCUCHA;

int socket_kernel_memory;
int server_kernel_scheduler;
#endif