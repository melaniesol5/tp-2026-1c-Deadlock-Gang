#ifndef MEMORYSTICK_GESTOR_H
#define MEMORYSTICK_GESTOR_H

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
extern t_config* memorystick_config;
extern t_log* memorystick_logger;
extern t_log* memorystick_debug_logger;

#endif