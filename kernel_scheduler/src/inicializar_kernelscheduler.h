#ifndef INICIALIZAR_KERNELSCHEDULER_H
#define INICIALIZAR_KERNELSCHEDULER_H

#include "kernelscheduler_gestor.h"

void inicializar_kernelscheduler(char *archivo_config);
void inicializar_logs(void);
void inicializar_config(char *archivo_config);

void analizar_estado_colas(void);
void inicializar_colas_planificador(void);

#endif