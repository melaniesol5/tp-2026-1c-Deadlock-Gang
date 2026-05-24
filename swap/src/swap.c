#include "swap.h"
#include "swap_kernelmemory.h"

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Uso: %s [archivo_config]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    inicializar_swap(argv[1]);
    conectar_a_kernel_memory();

    while(1) {
        atender_kernel_memory();
    }

    log_destroy(swap_logger);
    config_destroy(swap_config);
    return 0;
}