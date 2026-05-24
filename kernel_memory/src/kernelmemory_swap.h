#ifndef KERNELMEMORY_SWAP_H
#define KERNELMEMORY_SWAP_H

#include "kernelmemory_gestor.h"

void* atender_swap(void* arg);
void swap_escribir_bloque(int socket_swap, int32_t num_bloque, void* datos);
void swap_leer_bloque(int socket_swap, int32_t num_bloque, void* buffer_salida);

// Socket global para hablar con SWAP
extern int socket_swap;

#endif