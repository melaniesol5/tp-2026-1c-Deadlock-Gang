#ifndef PLANIFICADOR_KS_H
#define PLANIFICADOR_KS_H

#include "kernelscheduler_gestor.h"

void planificar(void);

void *hilo_new(void *arg);
void *hilo_ready(void *arg);
void *hilo_exec(void *arg);
void *hilo_exit(void *arg);
void *hilo_block(void *arg);

t_pcb *obtener_pcb_FIFO(int nivel);
t_pcb *obtener_pcb_RR(int nivel);
t_pcb *obtener_pcb_CMN(void);

t_cpu_conexion *seleccionar_cpu_libre(void);
void            dispatch_pcb_a_cpu(t_pcb *pcb, t_cpu_conexion *cpu);
void           *timer_quantum(void *arg);

bool hay_que_replanificar(void);
void enviar_interrupt_cpu(t_pcb *pcb, t_cpu_conexion *cpu);

#endif
