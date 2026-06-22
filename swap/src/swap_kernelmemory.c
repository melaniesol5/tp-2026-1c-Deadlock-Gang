#include "swap_kernelmemory.h"

void conectar_a_kernel_memory()
{
    socket_kernel_memory = crear_conexion(KERNEL_MEMORY_IP, KERNEL_MEMORY_PORT);
    handshake_cliente(socket_kernel_memory, swap_logger, MOD_SWAP);

    // Informar BLOCK_SIZE y SWAP_FILE_SIZE
    int32_t block_size = BLOCK_SIZE;
    int32_t swap_size  = SWAP_FILE_SIZE;
    send(socket_kernel_memory, &block_size, sizeof(int32_t), 0);
    send(socket_kernel_memory, &swap_size,  sizeof(int32_t), 0);

    log_info(swap_logger, "## Conectado a Kernel Memory");
}

void atender_kernel_memory()
{
    int32_t op_code;
    int bytes = recv(socket_kernel_memory, &op_code, sizeof(int32_t), MSG_WAITALL);
    if (bytes <= 0) {
        log_error(swap_logger, "Kernel Memory cerró la conexión");
        exit(EXIT_FAILURE);
    }

    switch (op_code) {
        case OP_ESCRITURA_BLOQUE:
            atender_escritura();
            break;
        case OP_LECTURA_BLOQUE:
            atender_lectura();
            break;
        default:
            log_warning(swap_logger, "Op code desconocido: %d", op_code);
            break;
    }
}

void atender_escritura()
{
    int32_t num_bloque;
    recv(socket_kernel_memory, &num_bloque, sizeof(int32_t), MSG_WAITALL);

    void* buffer = malloc(BLOCK_SIZE);
    recv(socket_kernel_memory, buffer, BLOCK_SIZE, MSG_WAITALL);

    log_info(swap_logger, "## Escritura del bloque: %d", num_bloque);

    FILE* f = fopen(SWAP_FILE_PATH, "r+b");
    fseek(f, num_bloque * BLOCK_SIZE, SEEK_SET);
    fwrite(buffer, 1, BLOCK_SIZE, f);
    fclose(f);
    free(buffer);

    int32_t ok = 1;
    send(socket_kernel_memory, &ok, sizeof(int32_t), 0);
}

void atender_lectura()
{
    int32_t num_bloque;
    recv(socket_kernel_memory, &num_bloque, sizeof(int32_t), MSG_WAITALL);

    log_info(swap_logger, "## Lectura del bloque: %d", num_bloque);

    void* buffer = malloc(BLOCK_SIZE);
    FILE* f = fopen(SWAP_FILE_PATH, "rb");
    fseek(f, num_bloque * BLOCK_SIZE, SEEK_SET);
    fread(buffer, 1, BLOCK_SIZE, f);
    fclose(f);

    send(socket_kernel_memory, buffer, BLOCK_SIZE, 0);
    free(buffer);
}