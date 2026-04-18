#ifndef SWAP_CONEXIONES_H
#define SWAP_CONEXIONES_H

#include "swap_gestor.h"

void conectar_a_kernel_memory();
void handshake_cliente(int socket);
void escuchar_operaciones();
void atender_escritura(int socket);
void atender_lectura(int socket);

#endif