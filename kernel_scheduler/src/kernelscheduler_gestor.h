#ifndef KERNELSCHEDULER_GESTOR_H
#define KERNELSCHEDULER_GESTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <commons/string.h>
#include <commons/log.h>
#include <commons/config.h>
<<<<<<< HEAD
#include <pthread.h>
=======
>>>>>>> features/entrega1
#include <utils/utils.h>

// archivos de configuracion
extern char* LOG_LEVEL;
<<<<<<< HEAD
extern char* PLANIFICATION_ALGORITHM;
extern char* QUEUES_ALGORITHMS;
extern char* RR_QUANTUM;
extern char* QUEUE_PREEMPTION;
extern char* SUSPENSION_TIMEOUT;
extern char* IP_KERNEL_MEMORY;
extern char* PUERTO_KERNEL_MEMORY;
extern char* PUERTO_ESCUCHA;
=======
>>>>>>> features/entrega1

// sockets

// variables globales
extern t_config* kernelscheduler_config;
extern t_log* kernelscheduler_logger;
extern t_log* kernelscheduler_debug_logger;

<<<<<<< HEAD
extern int socket_kernel_memory;

#endif
=======
#endif
>>>>>>> features/entrega1
