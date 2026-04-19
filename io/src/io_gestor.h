#ifndef IO_GESTOR_H
#define IO_GESTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <commons/string.h>
#include <commons/log.h>
#include <commons/config.h>
#include <utils/utils.h>

// archivos de configuracion
extern char* LOG_LEVEL;
extern char* IP_KERNEL_SCHEDULER;
extern char* PUERTO_KERNEL_SCHEDULER;

// sockets

// variables globales
extern t_config* io_config;
extern t_log* io_logger;
extern t_log* io_debug_logger;

extern int socket_kernel_scheduler;

#endif