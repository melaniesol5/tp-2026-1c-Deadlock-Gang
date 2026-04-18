#ifndef MEMORYSTICK_H
#define MEMORYSTICK_H

#include "memorystick_gestor.h"
#include "inicializar_memorystick.h"

char* LOG_LEVEL;
int MEMORY_DELAY;
char* PUERTO_ESCUCHA;
char* IP_KERNEL_MEMORY;
char* PUERTO_KERNEL_MEMORY;

t_config* memorystick_config;
t_log* memorystick_logger;
t_log* memorystick_debug_logger;

int server_memory_stick;
void* memoria_principal;
int conexion_kernel_memory;

void* atender_cpu(void* arg);
void* aceptar_conexiones_cpu(void* arg);

#endif