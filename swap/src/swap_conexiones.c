#include "swap_conexiones.h"

// Handshake: manda 1 y espera OK (0) de Kernel Memory
void handshake_cliente(int socket)
{
    int32_t handshake = 1;
    int32_t respuesta;
    send(socket, &handshake, sizeof(int32_t), 0);
    recv(socket, &respuesta, sizeof(int32_t), MSG_WAITALL);
    // Si respuesta != 0, algo falló — podés agregar manejo de error acá
}

void conectar_a_kernel_memory()
{
    socket_kernel_memory = crear_conexion(KERNEL_MEMORY_IP, KERNEL_MEMORY_PORT);
    handshake_cliente(socket_kernel_memory);

// Informar BLOCK_SIZE y SWAP_FILE_SIZE a Kernel Memory
    int32_t block_size = BLOCK_SIZE;
    int32_t swap_size  = SWAP_FILE_SIZE;
    send(socket_kernel_memory, &block_size, sizeof(int32_t), 0);
    send(socket_kernel_memory, &swap_size,  sizeof(int32_t), 0);

    log_info(swap_logger, "## Conectado a Kernel Memory");
}

// Loop principal: recibe op_code y despacha la operación correspondiente
void escuchar_operaciones()
{
    int32_t op_code;
    while (1)
    {
        int bytes = recv(socket_kernel_memory, &op_code, sizeof(int32_t), MSG_WAITALL);
        if (bytes <= 0) break; // Kernel Memory cerró la conexión

        switch (op_code)
        {
            case OP_ESCRITURA_BLOQUE:
                atender_escritura(socket_kernel_memory);
                break;
            case OP_LECTURA_BLOQUE:
                atender_lectura(socket_kernel_memory);
                break;
            default:
                log_warning(swap_logger, "Op code desconocido: %d", op_code);
                break;
        }
    }
}

void atender_escritura(int socket)
{
    // Recibir número de bloque
    int32_t num_bloque;
    recv(socket, &num_bloque, sizeof(int32_t), MSG_WAITALL);

    // Recibir contenido del bloque
    void* buffer = malloc(BLOCK_SIZE);
    recv(socket, buffer, BLOCK_SIZE, MSG_WAITALL);

    log_info(swap_logger, "## Escritura del bloque: %d", num_bloque);

    // Escribir en el archivo swap
    FILE* f = fopen(SWAP_FILE_PATH, "r+b");
    fseek(f, num_bloque * BLOCK_SIZE, SEEK_SET);
    fwrite(buffer, 1, BLOCK_SIZE, f);
    fclose(f);
    free(buffer);

    // Confirmar escritura exitosa
    int32_t ok = 1;
    send(socket, &ok, sizeof(int32_t), 0);
}

void atender_lectura(int socket)
{
    // Recibir número de bloque
    int32_t num_bloque;
    recv(socket, &num_bloque, sizeof(int32_t), MSG_WAITALL);

    log_info(swap_logger, "## Lectura del bloque: %d", num_bloque);

    // Leer del archivo swap
    void* buffer = malloc(BLOCK_SIZE);
    FILE* f = fopen(SWAP_FILE_PATH, "rb");
    fseek(f, num_bloque * BLOCK_SIZE, SEEK_SET);
    fread(buffer, 1, BLOCK_SIZE, f);
    fclose(f);

    // Enviar los bytes leídos
    send(socket, buffer, BLOCK_SIZE, 0);
    free(buffer);
}