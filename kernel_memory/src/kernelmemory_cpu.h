#ifndef KERNELMEMORY_CPU_H
#define KERNELMEMORY_CPU_H

#include "kernelmemory_gestor.h"

void* atender_cpu(void* arg);
void atender_fetch(int socket);
void atender_leer_mock(int socket);
void atender_escribir_mock(int socket);

#endif