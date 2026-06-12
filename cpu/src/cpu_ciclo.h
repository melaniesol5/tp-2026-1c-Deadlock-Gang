#ifndef CPU_CICLO_H
#define CPU_CICLO_H

#include "cpu_gestor.h"
#include <stdbool.h>

char *fetch(uint32_t pid, uint32_t pc);
char **decode(char *instruccion);
void execute(char **tokens, t_contexto *ctx);
bool check_interrupt(void);
void ciclo_instruccion(t_contexto *ctx);


#endif