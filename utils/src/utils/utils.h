#include <commons/log.h>
#include <sys/socket.h>
#include <netdb.h>
#include <string.h>

typedef enum {
    SLEEP_OP   = 1,
    STDIN_OP   = 2,
    STDOUT_OP  = 3,
} t_cod_op;

int crear_conexion(char *ip, char *puerto);
int iniciar_servidor(char *puerto, t_log *un_log, char *mensaje_server);
int esperar_cliente(int socket_servidor, t_log *un_log, char *mensaje);
void handshake_servidor(int socket_servidor);
void handshake_cliente(int socket_conexion, t_log *logger);
