#include "inicializar_kernelscheduler.h"

void inicializar_kernelscheduler(char *archivo_config)
{
    inicializar_logs();
    inicializar_config(archivo_config);
    analizar_estado_colas();
    inicializar_colas_planificador();
}

void inicializar_logs(void)
{
    kernelscheduler_logger = log_create("kernelscheduler.log", "KS_LOG", true, LOG_LEVEL_INFO);
    kernelscheduler_debug_logger = log_create("kernelscheduler_debug.log", "KS_DBG", true, LOG_LEVEL_DEBUG);
}

void inicializar_config(char *archivo_config)
{
    kernelscheduler_config = config_create(archivo_config);
    LOG_LEVEL = config_get_string_value(kernelscheduler_config, "LOG_LEVEL");
    PLANIFICATION_ALGORITHM = config_get_string_value(kernelscheduler_config, "PLANIFICATION_ALGORITHM");
    QUEUES_ALGORITHMS = config_get_string_value(kernelscheduler_config, "QUEUES_ALGORITHMS");
    RR_QUANTUM = config_get_string_value(kernelscheduler_config, "RR_QUANTUM");
    QUEUE_PREEMPTION = config_get_string_value(kernelscheduler_config, "QUEUE_PREEMPTION");
    SUSPENSION_TIMEOUT = config_get_string_value(kernelscheduler_config, "SUSPENSION_TIMEOUT");
    IP_KERNEL_MEMORY = config_get_string_value(kernelscheduler_config, "IP_KERNEL_MEMORY");
    PUERTO_KERNEL_MEMORY = config_get_string_value(kernelscheduler_config, "PUERTO_KERNEL_MEMORY");
    PUERTO_ESCUCHA      = config_get_string_value(kernelscheduler_config, "PUERTO_ESCUCHA");
    PUERTO_INTERRUPCION = config_get_string_value(kernelscheduler_config, "PUERTO_INTERRUPCION");
}

void analizar_estado_colas(void)
{
    char *raw    = string_duplicate(QUEUES_ALGORITHMS);
    char *inicio = strchr(raw, '[');
    inicio = inicio ? inicio + 1 : raw;
    char *fin = strchr(inicio, ']');
    if (fin) *fin = '\0';

    char **partes = string_split(inicio, ",");
    n_niveles_cmn = 0;

    for (int i = 0; partes[i] != NULL && i < MAX_NIVELES_CMN; i++) {
        string_to_upper(partes[i]);
        algoritmos_colas[i] = (strcmp(partes[i], "RR") == 0) ? ALG_RR : ALG_FIFO;
        n_niveles_cmn++;
        free(partes[i]);
    }
    free(partes);
    free(raw);

    log_info(kernelscheduler_logger, "CMN: %d niveles parseados de '%s'",
             n_niveles_cmn, QUEUES_ALGORITHMS);
}

void inicializar_colas_planificador(void) 
{

    cola_new        = list_create();
    cola_exec       = list_create();
    cola_block      = list_create();
    cola_susp_block = list_create();
    cola_susp_ready = list_create();
    cola_exit       = list_create();
    cpus_conectadas     = list_create();
    ios_conectadas      = list_create();
    cola_pendientes_io  = list_create();

    for (int i = 0; i < n_niveles_cmn; i++) {
        colas_ready[i] = list_create();
        pthread_mutex_init(&mutex_colas_ready[i], NULL);
    }

    pthread_mutex_init(&mutex_new,        NULL);
    pthread_mutex_init(&mutex_exec,       NULL);
    pthread_mutex_init(&mutex_block,      NULL);
    pthread_mutex_init(&mutex_susp_block, NULL);
    pthread_mutex_init(&mutex_susp_ready, NULL);
    pthread_mutex_init(&mutex_exit,       NULL);
    pthread_mutex_init(&mutex_cpus,           NULL);
    pthread_mutex_init(&mutex_hubo_desalojo,  NULL);
    pthread_mutex_init(&mutex_ios,            NULL);
    pthread_mutex_init(&mutex_pendientes_io,  NULL);


    sem_init(&sem_new,          0, 0);
    sem_init(&sem_ready,        0, 0);
    sem_init(&sem_exec,         0, 0);
    sem_init(&sem_block,        0, 0);
    sem_init(&sem_exit,         0, 0);
    sem_init(&cpu_libre,        0, 0);
    sem_init(&sem_hubo_desalojo,0, 0);
   
    hubo_desalojo = false;

    log_info(kernelscheduler_logger,
             "Colas y semáforos inicializados (%d niveles CMN)", n_niveles_cmn); 
}