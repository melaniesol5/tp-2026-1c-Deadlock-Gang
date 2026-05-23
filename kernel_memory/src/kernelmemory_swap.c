#include "kernelmemory_swap.h"

int socket_swap = -1;

// Este hilo se llama desde el main de kernelmemory cuando SWAP se conecta
void* atender_swap(void* arg)
{
    int socket = *(int*)arg;
    free(arg);
    socket_swap = socket;

    // Recibir info inicial de SWAP
    int32_t block_size, swap_size;
    recv(socket_swap, &block_size, sizeof(int32_t), MSG_WAITALL);
    recv(socket_swap, &swap_size,  sizeof(int32_t), MSG_WAITALL);   
    
    SWAP_BLOCK_SIZE = block_size;

    log_info(kernel_memory_logger, "## SWAP conectado - BLOCK_SIZE: %d, SWAP_SIZE: %d",
             block_size, swap_size);    
     // No hay loop acá porque SWAP no manda op_codes espontáneamente;
    // Kernel Memory es quien inicia las operaciones llamando a
    // swap_escribir_bloque() y swap_leer_bloque() cuando lo necesita.
    return NULL;
}

// Kernel Memory llama a esta función cuando quiere escribir un bloque en SWAP
void swap_escribir_bloque(int socket_swap, int32_t num_bloque, void* datos)
{
    // 1. Mandar op_code
    int32_t op = OP_ESCRITURA_BLOQUE;
    send(socket_swap, &op, sizeof(int32_t), 0);

    // 2. Mandar número de bloque
    send(socket_swap, &num_bloque, sizeof(int32_t), 0);

    // 3. Mandar contenido (tamaño = BLOCK_SIZE, definido en config)
    send(socket_swap, datos, SWAP_BLOCK_SIZE, 0);

    // 4. Esperar confirmación
    int32_t confirmacion;
    recv(socket_swap, &confirmacion, sizeof(int32_t), MSG_WAITALL);

    if (confirmacion == 1)
        log_info(kernel_memory_logger, "## Escritura en SWAP bloque %d: OK", num_bloque);
    else
        log_error(kernel_memory_logger, "## Escritura en SWAP bloque %d: ERROR", num_bloque);
}

// Kernel Memory llama a esta función cuando quiere leer un bloque de SWAP
void swap_leer_bloque(int socket_swap, int32_t num_bloque, void* buffer_salida)
{
    // 1. Mandar op_code
    int32_t op = OP_LECTURA_BLOQUE;
    send(socket_swap, &op, sizeof(int32_t), 0);

    // 2. Mandar número de bloque
    send(socket_swap, &num_bloque, sizeof(int32_t), 0);

    // 3. Recibir los bytes del bloque
    recv(socket_swap, buffer_salida, SWAP_BLOCK_SIZE, MSG_WAITALL);
}