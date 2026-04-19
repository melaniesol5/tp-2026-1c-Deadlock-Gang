#ifndef INICIALIZAR_SWAP_H
#define INICIALIZAR_SWAP_H

#include "swap_gestor.h" 
#include <stdio.h>         
#include <unistd.h> 

void inicializar_swap(char *archivo_config);
void inicializar_logs();
void inicializar_config(char *archivo_config);
void inicializar_swap_file();

#endif