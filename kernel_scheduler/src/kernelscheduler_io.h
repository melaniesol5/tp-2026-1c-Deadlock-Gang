#ifndef KERNELSCHEDULER_IO_H
#define KERNELSCHEDULER_IO_H

#include "kernelscheduler_gestor.h"

void *aceptar_conexion_io(void *arg);
void *aceptar_interrupt_cpu(void *arg);
void *atender_io(void *io_conexion);
void *atender_cpu(void *cpu_conexion);

#endif
