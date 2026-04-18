#ifndef CPU_GESTOR_H
#define CPU_GESTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <commons/string.h>
#include <commons/log.h>
#include <commons/config.h>
#include <utils/utils.h>

// archivos de configuracion
extern char* LOG_LEVEL;

// sockets
typedef struct {
    char* nombre_modulo;
    char* ip;
    char* puerto;
    int socket_resultado; // Para guardar el socket una vez conectado
} t_conexion_args;

// Prototipo de la función que ejecutará cada hilo
void* hilo_conexion_cliente(void* args);

// variables globales
extern t_config* cpu_config;
extern t_log* cpu_logger;
extern t_log* cpu_debug_logger;

#endif
