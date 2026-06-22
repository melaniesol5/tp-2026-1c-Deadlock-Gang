#ifndef CPU_GESTOR_H
#define CPU_GESTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <commons/string.h>
#include <commons/log.h>
#include <commons/config.h>
#include <utils/utils.h>

extern char* LOG_LEVEL;
extern char* IP_KERNEL_SCHEDULER;
extern char* PUERTO_KERNEL_SCHEDULER;
extern char* PUERTO_KERNEL_INTERRUPT;  // canal exclusivo de interrupciones
extern char* IP_KERNEL_MEMORY;
extern char* PUERTO_KERNEL_MEMORY;

extern int socket_kernel_scheduler; // canal dispatch
extern int socket_kernel_interrupt; // canal interrupt
extern int socket_kernel_memory;

extern t_config* cpu_config;
extern t_log* cpu_logger;
extern t_log* cpu_debug_logger;

#endif
