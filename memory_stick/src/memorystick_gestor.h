#ifndef MEMORYSTICK_GESTOR_H
#define MEMORYSTICK_GESTOR_H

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
extern int MEMORY_DELAY;
extern char* PUERTO_ESCUCHA;
extern char* IP_KERNEL_MEMORY;
extern char* PUERTO_KERNEL_MEMORY;

// sockets

// variables globales
extern t_config* memorystick_config;
extern t_log* memorystick_logger;
extern t_log* memorystick_debug_logger;
extern int server_memory_stick;
extern void* memoria_princial;
extern int conexion_kernel_memory;

#endif