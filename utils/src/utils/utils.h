#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <commons/log.h>
#include <sys/socket.h>
#include <netdb.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

// los registros
typedef struct {
    uint32_t PC;
    uint8_t  AX;
    uint8_t  BX;
    uint8_t  CX;
    uint8_t  DX;
    uint32_t EAX;
    uint32_t EBX;
    uint32_t ECX;
    uint32_t EDX;
    uint32_t SI;
    uint32_t DI;
} t_registros_cpu;

typedef struct {
    uint32_t        pid;
    t_registros_cpu registros;
} t_contexto;

typedef enum {
    SLEEP_OP   = 1,
    STDIN_OP   = 2,
    STDOUT_OP  = 3,
    DESPACHAR_PCB    = 4,  // KS → CPU: enviar PCB a ejecutar
    FIN_QUANTUM      = 5,  // CPU → KS: quantum agotado (RR)
    PROCESO_FINALIZO = 6,  // CPU → KS: EXIT syscall
    INTERRUPCION     = 7,  // KS → CPU: desalojar proceso actual
    RTA_INTERRUPCION = 8,  // CPU → KS: PCB con contexto actualizado post-desalojo
    NUEVA_CPU        = 9,  // CPU → KS: handshake de registro
    LEER_MEMORIA     = 10, // KS → Memory: leer N bytes en dirección lógica
    RTA_LEER_MEMORIA = 11, // Memory → KS: bytes leídos
    ESCRIBIR_MEMORIA = 12, // KS → Memory: escribir N bytes en dirección lógica
    RTA_ESCRIBIR_MEM = 13, // Memory → KS: OK/ERROR
    IO_TERMINADO     = 14, // IO → KS: operación completada
    NUEVA_IO         = 15, // IO → KS: handshake de registro
    FETCH_INSTRUCCION = 16, // CPU pide instrucción
    RTA_FETCH         = 17, // Memory responde con instrucción
    ESPACIO_LIBRE     = 18, // CPU/Scheduler pregunta cuánta memoria hay
    RTA_ESPACIO_LIBRE = 19, // Memory responde con valor fijo (mock)
} t_cod_op;

typedef struct {
    int   size;
    void *stream;
} t_buffer;

typedef struct {
    t_cod_op  codigo_operacion;
    t_buffer *buffer;
} t_paquete;

int crear_conexion(char *ip, char *puerto);
int iniciar_servidor(char *puerto, t_log *un_log, char *mensaje_server);
int esperar_cliente(int socket_servidor, t_log *un_log, char *mensaje);
void handshake_servidor(int socket_servidor);
void handshake_cliente(int socket_conexion, t_log *logger);

t_paquete *crear_paquete(void);
void       crear_buffer(t_paquete *paquete);
void       agregar_a_paquete(t_paquete *paquete, void *valor, int tamanio);
void      *serializar_paquete(t_paquete *paquete, int bytes);
void       enviar_paquete(t_paquete *paquete, int socket_cliente);
void       eliminar_paquete(t_paquete *paquete);
void       eliminar_buffer(t_buffer *buffer);

int       recibir_operacion(int socket_cliente);
void     *recibir_buffer(int *size, int socket_cliente);
t_buffer *recibir_buffer_sin_codigo(int socket_cliente);

#endif