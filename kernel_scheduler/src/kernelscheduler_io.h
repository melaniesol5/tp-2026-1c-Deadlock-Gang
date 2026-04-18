#ifndef KERNELSCHEDULER_IO_H
#define KERNELSCHEDULER_IO_H

#include "kernelscheduler_gestor.h"

void *aceptar_conexion_io(void *arg);
void *atender_io(void *socket_cliente);

#endif
