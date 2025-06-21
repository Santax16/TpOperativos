#include "globalCpu.h"
#include <utils/semaforos.h>
#include <utils/utilsServer.h>
#include "structsCpu.h"
#include "cpu_cycle.h"

pthread_t cpu_pthread;
pthread_t dispatch_thread;
pthread_t interrupt_thread;
pthread_t memory_thread;

sem_t connection_semaphore;

char * ip_memoria;
char * puerto_memoria;
char * ip_kernel;
char * puerto_kernel_dispatch;
char * puerto_kernel_interrupt;
char * entradas_TLB;
char * reemplazo_TLB;
char * entradas_cache;
char * reemplazo_cache;
char * retardo_cache;
char * log_level;

//Sockets
int socket_dispatch;
int socket_interrupt;
int memory_cpu_socket;

//Cache
t_tlb_general* tlb;
int current_pid;
int page_size;
int entries_per_table;
int page_levels;

//Logger
t_log* loggerCPU;


t_op_code conection;

int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Uso: %s [identificador]\n", argv[0]);
        return EXIT_FAILURE;
    }
   
    char* identifier = argv[1];

    t_config * configCPU = config_create("cpu.config");
    read_configs_cpu(configCPU);

    loggerCPU = log_create(string_from_format("%s.log", identifier), "cpu", 1, LOG_LEVEL_TRACE);
    log_debug(loggerCPU, "CPU %s iniciada", identifier);

    t_cpu_memory_args * memory_args = malloc(sizeof(t_cpu_memory_args));
    memory_args->ip = ip_memoria;
    memory_args->port = puerto_memoria;

    t_cpu_args *dispatch_args = malloc(sizeof(t_cpu_args));
    dispatch_args->port = puerto_kernel_dispatch;
    dispatch_args->ip = ip_kernel;
    dispatch_args->identifier = identifier;

    t_cpu_args *interrupt_args = malloc(sizeof(t_cpu_args));
    interrupt_args->port = puerto_kernel_interrupt;
    interrupt_args->ip = ip_kernel;
    interrupt_args->identifier = identifier;

    memory_cpu_socket = connect_cpu_as_client_memory (ip_memoria, HANDSHAKE_CPU, puerto_memoria, "memoria", identifier);
    socket_dispatch = connect_cpu_as_client_kernel(ip_kernel,HANDSHAKE_DISPATCH, puerto_kernel_dispatch, "kernel", identifier);
    socket_interrupt = connect_cpu_as_client_kernel(ip_kernel, HANDSHAKE_INTERRUPT, puerto_kernel_interrupt, "kernel",identifier);

    printf("\n----------------------------------------------------------Conexiones Iniciales Hechas--------------------------------------------------------------------------\n\n");
    
    //PUSE UN HILO QUE SIEMPRE ESTE CHEQUEANDO SI HAY INTERRUPCIONES O NO
    pthread_create(&interrupt_thread, NULL, handle_interrupt, NULL);
    pthread_detach(interrupt_thread);

    //--------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------
    //SANTI Y MARO ACA VAN A TENER QUE TENER EN CUENTA QUE SON MULTIPLES CPUS, NO SE COMO LO PODRIAN O QUE TIENEN QUE HACER
    //NO SE SI LO PENSARON O SABEN COMO LO VAN A HACER
    //--------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------



    while(1){

        t_package * package = receive_package_CPU(socket_dispatch);

        if (package == NULL) {
          log_error(loggerCPU, "Error al recibir el paquete de Kernel. \n");
          //ACA DEBERIA PASAR ALGO COMO QUE SE MUERA LA CPU O QUE ESPERE QUE LE LLEGUE ALGO CORRECTO NO SE.
        }

        t_buffer_PID_PC_to_CPU *buffer_to_use = deserialize_buffer_PID_PC_to_CPU(package->buffer);

        log_debug(loggerCPU, "Recibido PID: %d con PC: %d \n", buffer_to_use->PID, buffer_to_use->PC);

        //ACA QUIZAS PODRIAMOS HACER QUE CPU LE MANDE UN EXEC_OK O ALGO DICEINDOLE QUE LE LLEGO BIEN
        //ESO ES LO QUE HACE NICO Y ME PARECE BUENA IDEA

        switch (package->op_code) 
        {
            case EXEC_PROC:
              
                cpu_context_t *context = init_cpu_context(buffer_to_use->PID, buffer_to_use->PC);
                int fetch_result = fetch_instruction(context);                

                if(fetch_result == -1){
                  log_debug(loggerCPU, "Proceso termino ejecucion: PID %d \n", buffer_to_use->PID);
                  //ACA AVISARIA A KERNEL QUE EL PROCESO TERMINO O ALGO TIENE QUE PASAR CALCULO
                }

                //ESTOS DE ACA SON BOOLS ¿? COMO Y QUE HAY QUE HACER CON ELLOS
                //XQ SON BOOLS?
                decode_instruction(context);
                execute_instruction(context);


                
                break;
          
          default:
              log_error(loggerCPU, "Operacion desconocida: %d", package->op_code);
              break;
        }
     
    }
  
    

    while(1)
    {
      //asas
    }

    log_destroy(loggerCPU);
    config_destroy(configCPU);
        
    return EXIT_SUCCESS;

// Inicializar TLB
 tlb = malloc(sizeof(t_tlb_general));
 if (strcmp(reemplazo_TLB, "FIFO") == 0) {
   init_tlb_general(tlb, atoi(entradas_TLB), FIFO, loggerCPU);
 }else {
  init_tlb_general(tlb, atoi(entradas_TLB), LRU, loggerCPU);
}
}


