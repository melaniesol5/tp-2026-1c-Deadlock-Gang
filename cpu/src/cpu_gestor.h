#ifndef CPU_GESTOR_H
#define CPU_GESTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <commons/string.h>
#include <commons/log.h>
#include <commons/config.h>
#include <utils/utils.h>

extern char* LOG_LEVEL;

extern int socket_kernel_scheduler;
extern int socket_kernel_memory;

typedef struct {
    char* nombre_modulo;
    char* ip;
    char* puerto;
    int socket_resultado;
} t_conexion_args;

void* hilo_conexion_cliente(void* args);

extern t_config* cpu_config;
extern t_log* cpu_logger;
extern t_log* cpu_debug_logger;

#endif
