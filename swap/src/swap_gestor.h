#ifndef SWAP_GESTOR_H
#define SWAP_GESTOR_H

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

// variables globales
extern t_config* swap_config;
extern t_log* swap_logger;
extern t_log* swap_debug_logger;

#endif