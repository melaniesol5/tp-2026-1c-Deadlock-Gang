#ifndef KERNELSCHEDULER_GESTOR_H
#define KERNELSCHEDULER_GESTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <commons/string.h>
#include <commons/log.h>
#include <commons/config.h>
#include <commons/collections/list.h>
#include <pthread.h>
#include <semaphore.h>
#include <utils/utils.h>

// 7 estados 
typedef enum {
    NEW,
    READY,
    EXEC,
    BLOCK,
    SUSP_BLOCK,
    SUSP_READY,
    EXIT
} t_estado_proceso; 

// los registros
typedef struct {
    uint32_t PC;
    uint32_t AX;
    uint32_t BX;
    uint32_t CX;
    uint32_t DX;
    uint32_t SI;
    uint32_t DI;
} t_registros_cpu;

//el pcb
typedef struct {
    uint32_t         pid;
    t_estado_proceso estado;
    int              nivel_cmn;         // (0 = mayor prioridad)
    t_registros_cpu  registros;
    int              quantum_restante;  // ms restantes del quantum RR activo
} t_pcb;

//conexión con CPU (dos canales: dispatch e interrupt)
typedef struct {
    int      socket_cpu;       // canal de dispatch (PCBs)
    int      socket_interrupt; // canal exclusivo de interrupciones
    uint32_t cpu_id;           // identificador único (PID del proceso CPU)
    bool     ocupada;
    uint32_t pid_ejecutando;
} t_cpu_conexion;

// conexión con IO
typedef struct {
    int      socket_io;
    bool     ocupada;
    uint32_t pid_atendiendo;
} t_io_conexion;

// request de IO que no pudo delegarse porque no había IO libre
typedef struct {
    uint32_t pid;
    uint32_t tiempo;
    int      op;   // SLEEP_OP, STDIN_OP, STDOUT_OP
} t_io_pendiente;

#define MAX_NIVELES_CMN 10
typedef enum { ALG_FIFO, ALG_RR } t_alg_cola;

extern char* LOG_LEVEL;
extern char* PLANIFICATION_ALGORITHM;
extern char* QUEUES_ALGORITHMS;

// archivos de configuracion
extern char* LOG_LEVEL;
extern char* PLANIFICATION_ALGORITHM;
extern char* QUEUES_ALGORITHMS;
extern char* RR_QUANTUM;
extern char* QUEUE_PREEMPTION;
extern char* SUSPENSION_TIMEOUT;
extern char* IP_KERNEL_MEMORY;
extern char* PUERTO_KERNEL_MEMORY;
extern char* PUERTO_ESCUCHA;
extern char* PUERTO_INTERRUPCION;

// sockets
extern int socket_kernel_memory;
extern int server_kernel_scheduler;
extern int server_interrupt;

// variables globales
extern t_config* kernelscheduler_config;
extern t_log* kernelscheduler_logger;
extern t_log* kernelscheduler_debug_logger;

extern t_list *cola_new;
extern t_list *colas_ready[MAX_NIVELES_CMN]; // 1 t_lit por nivels
extern t_list *cola_exec;
extern t_list *cola_block;
extern t_list *cola_susp_block;
extern t_list *cola_susp_ready;
extern t_list *cola_exit;

extern int        n_niveles_cmn;
extern t_alg_cola algoritmos_colas[MAX_NIVELES_CMN];

extern pthread_mutex_t mutex_new;
extern pthread_mutex_t mutex_colas_ready[MAX_NIVELES_CMN];
extern pthread_mutex_t mutex_exec;
extern pthread_mutex_t mutex_block;
extern pthread_mutex_t mutex_susp_block;
extern pthread_mutex_t mutex_susp_ready;
extern pthread_mutex_t mutex_exit;

extern sem_t sem_new;
extern sem_t sem_ready;
extern sem_t sem_exec;
extern sem_t sem_block;
extern sem_t sem_exit;

extern t_list          *cpus_conectadas;
extern pthread_mutex_t  mutex_cpus;
extern sem_t            cpu_libre;
extern bool             hubo_desalojo;
extern pthread_mutex_t  mutex_hubo_desalojo;
extern sem_t            sem_hubo_desalojo;

extern t_list          *ios_conectadas;
extern pthread_mutex_t  mutex_ios;

extern t_list          *cola_pendientes_io;
extern pthread_mutex_t  mutex_pendientes_io;

//declaro planificación
char  *estado_to_string(t_estado_proceso estado);
t_pcb *tomar_primer_pcb_de_cola(t_list *lista, pthread_mutex_t *mutex);
void   agregar_pcb_a_cola(t_list *cola, pthread_mutex_t *mutex,
                           t_pcb *pcb, t_estado_proceso nuevo_estado);
void   mover_pcb_entre_colas(t_list *cola_origen, pthread_mutex_t *mutex_origen,
                              t_list *cola_destino, pthread_mutex_t *mutex_destino,
                              t_pcb *pcb, t_estado_proceso nuevo_estado);
void   planificar(void);

#endif

