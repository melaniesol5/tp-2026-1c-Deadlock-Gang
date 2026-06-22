#include "utils.h"

int crear_conexion(char *ip, char *puerto)
{
	int errores;
	struct addrinfo hints;
	struct addrinfo *server_info;

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;

	errores = getaddrinfo(ip, puerto, &hints, &server_info);
	if(errores!=0){
		return -1;
	}

	int socket_cliente;
	socket_cliente = socket(server_info->ai_family,
							server_info->ai_socktype,
							server_info->ai_protocol);
	
	errores = connect(socket_cliente, server_info->ai_addr, server_info->ai_addrlen);
	if(errores!=0){
		return -1;
	}

	freeaddrinfo(server_info);

	return socket_cliente;
}

void handshake_cliente(int socket_cliente, t_log *logger, t_modulo tipo)
{
	int32_t handshake = (int32_t)tipo;
	int32_t resultOk = 0;

	send(socket_cliente, &handshake, sizeof(int32_t), 0);
	recv(socket_cliente, &handshake, sizeof(int32_t), MSG_WAITALL);
	printf("handshake recibido: %d\n", handshake);

	if(handshake == resultOk)
	{
		log_info(logger, "Handshake cliente exitoso");
	}
	else
	{
		log_error(logger, "Handshake cliente fallido");
		exit(EXIT_FAILURE);
	}
}

int esperar_cliente(int socket_servidor, t_log *un_log, char *mensaje)
{
	struct sockaddr_in dir_cliente;
    socklen_t tam_dir = sizeof(struct sockaddr_in);

    int socket_cliente = accept(socket_servidor, (struct sockaddr*) &dir_cliente, &tam_dir);
	
	if (socket_cliente == -1) {
    log_error(un_log, "Error al aceptar cliente: %s", mensaje);
    return -1;
}
    log_trace(un_log, "Cliente conectado: %s", mensaje);

    return socket_cliente;
}

int iniciar_servidor(char *puerto, t_log *un_log, char *mensaje_server)
{
    int socket_servidor;
    struct addrinfo hints, *servinfo;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    getaddrinfo(NULL, puerto, &hints, &servinfo);

    socket_servidor = socket(servinfo->ai_family,
                             servinfo->ai_socktype,
                             servinfo->ai_protocol);

    int opt = 1;
    setsockopt(socket_servidor, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt));
    setsockopt(socket_servidor, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    bind(socket_servidor, servinfo->ai_addr, servinfo->ai_addrlen);
    listen(socket_servidor, SOMAXCONN);

    freeaddrinfo(servinfo);
    log_trace(un_log, "Server: %s", mensaje_server);

    return socket_servidor;
}

int handshake_servidor(int socket_conexion)
{
	int32_t handshake;
	int32_t resultOk = 0;
	int32_t resultError = 1;

	recv(socket_conexion, &handshake, sizeof(int32_t), MSG_WAITALL);
	printf("handshake recibido en servidor: %d\n", handshake);
	if (handshake >= MOD_KERNEL_MEMORY && handshake <= MOD_MEMORY_STICK)
	{
		int r = send(socket_conexion, &resultOk, sizeof(int32_t), 0);
		printf("servidor mando 0, resultado send: %d\n", r);
		return handshake;
	}
	else
	{
		send(socket_conexion, &resultError, sizeof(int32_t), 0);
		return -1;
	}
}


t_paquete *crear_paquete(void) {
    t_paquete *paquete = malloc(sizeof(t_paquete));
    paquete->buffer = malloc(sizeof(t_buffer));
    paquete->buffer->size = 0;
    paquete->buffer->stream = NULL;
    return paquete;
}

void crear_buffer(t_paquete *paquete) {
    paquete->buffer = malloc(sizeof(t_buffer));
    paquete->buffer->size = 0;
    paquete->buffer->stream = NULL;
}

void agregar_a_paquete(t_paquete *paquete, void *valor, int tamanio) {
    paquete->buffer->stream = realloc(paquete->buffer->stream,
                                      paquete->buffer->size + tamanio);
    memcpy(paquete->buffer->stream + paquete->buffer->size, valor, tamanio);
    paquete->buffer->size += tamanio;
}

void *serializar_paquete(t_paquete *paquete, int bytes) {
    void *magic = malloc(bytes);
    int offset = 0;
    memcpy(magic + offset, &(paquete->codigo_operacion), sizeof(int));
    offset += sizeof(int);
    memcpy(magic + offset, &(paquete->buffer->size), sizeof(int));
    offset += sizeof(int);
    memcpy(magic + offset, paquete->buffer->stream, paquete->buffer->size);
    return magic;
}

void enviar_paquete(t_paquete *paquete, int socket_cliente) {
    int bytes = sizeof(int) * 2 + paquete->buffer->size;
    void *a_enviar = serializar_paquete(paquete, bytes);
    send(socket_cliente, a_enviar, bytes, 0);
    free(a_enviar);
}

void eliminar_paquete(t_paquete *paquete) {
    free(paquete->buffer->stream);
    free(paquete->buffer);
    free(paquete);
}

void eliminar_buffer(t_buffer *buffer) {
    free(buffer->stream);
    free(buffer);
}

void *recibir_buffer(int *size, int socket_cliente) {
    void *buffer;
    recv(socket_cliente, size, sizeof(int), MSG_WAITALL);
    buffer = malloc(*size);
    recv(socket_cliente, buffer, *size, MSG_WAITALL);
    return buffer;
}

t_buffer *recibir_buffer_sin_codigo(int socket_cliente) {
    t_buffer *buffer = malloc(sizeof(t_buffer));
    recv(socket_cliente, &buffer->size, sizeof(int), MSG_WAITALL);
    buffer->stream = malloc(buffer->size);
    recv(socket_cliente, buffer->stream, buffer->size, MSG_WAITALL);
    return buffer;
}


int recibir_operacion(int socket_cliente)
{
	int cod_op;
	if(recv(socket_cliente, &cod_op, sizeof(int), MSG_WAITALL) <= 0)
	{
		return -1;
	}
	return cod_op;
}
