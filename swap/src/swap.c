#include "swap.h"

int main()
{
    inicializar_swap();
    //conexiones
    conectar_a_kernel_memory();
    escuchar_operaciones();

    return 0;
}