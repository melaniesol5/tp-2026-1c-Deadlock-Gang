#ifndef IO_H
#define IO_H

#include "io_gestor.h"
#include "inicializar_io.h"

// variables globales
t_config* io_config;
t_log* io_logger;
t_log* io_debug_logger;

char* LOG_LEVEL;
char* IP_KERNEL_SCHEDULER;
char* PUERTO_KERNEL_SCHEDULER;

int socket_kernel_scheduler;

#endif