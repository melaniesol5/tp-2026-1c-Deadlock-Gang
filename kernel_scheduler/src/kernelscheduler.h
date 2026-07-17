#ifndef KERNELSCHEDULER_H
#define KERNELSCHEDULER_H

#include "kernelscheduler_gestor.h"
#include "inicializar_kernelscheduler.h"
#include "kernelscheduler_io.h"
#include "planificador_ks.h"

// config
t_config* kernelscheduler_config;
t_log* kernelscheduler_logger;
t_log* kernelscheduler_debug_logger;
char* LOG_LEVEL;
char* PLANIFICATION_ALGORITHM;
char* QUEUES_ALGORITHMS;
char* RR_QUANTUM;
char* QUEUE_PREEMPTION;
char* SUSPENSION_TIMEOUT;
char* IP_KERNEL_MEMORY;
char* PUERTO_KERNEL_MEMORY;
char* PUERTO_ESCUCHA;
char* PUERTO_INTERRUPCION;

int socket_kernel_memory;
int server_kernel_scheduler;
int server_interrupt;

t_list *cola_new;
t_list *colas_ready[MAX_NIVELES_CMN];
t_list *cola_exec;
t_list *cola_block;
t_list *cola_susp_block;
t_list *cola_susp_ready;
t_list *cola_exit;

int        n_niveles_cmn;
t_alg_cola algoritmos_colas[MAX_NIVELES_CMN];

pthread_mutex_t mutex_new;
pthread_mutex_t mutex_colas_ready[MAX_NIVELES_CMN];
pthread_mutex_t mutex_exec;
pthread_mutex_t mutex_block;
pthread_mutex_t mutex_susp_block;
pthread_mutex_t mutex_susp_ready;
pthread_mutex_t mutex_exit;

sem_t sem_new;
sem_t sem_ready;
sem_t sem_exec;
sem_t sem_block;
sem_t sem_exit;

t_list          *cpus_conectadas;
pthread_mutex_t  mutex_cpus;
sem_t            cpu_libre;
bool             hubo_desalojo;
pthread_mutex_t  mutex_hubo_desalojo;
sem_t            sem_hubo_desalojo;

t_list          *ios_conectadas;
pthread_mutex_t  mutex_ios;

t_list          *cola_pendientes_io;
pthread_mutex_t  mutex_pendientes_io;

#endif