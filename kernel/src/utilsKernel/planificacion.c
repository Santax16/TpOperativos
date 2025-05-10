#include <utilsKernel/planificacion.h>

t_log * logger1;

//Semaforos 
sem_t large_term_semaphore;

//Colas que vamos a usar
t_list *new_queue;
t_queue *ready_queue;
t_queue *exec_queue;
t_queue *block_queue;
t_queue *susp_block_queue;
t_queue *susp_ready_queue;
t_queue *exit_queue;

//Inciamos las colas
void start_queues(){
    new_queue = list_create();
    ready_queue = queue_create();
    exec_queue = queue_create();
    block_queue = queue_create();
    susp_block_queue = queue_create();
    susp_ready_queue = queue_create();
    exit_queue = queue_create();
}

//Destruimos las colas
void destroy_queues(){
    list_destroy_and_destroy_elements(new_queue, free);
    queue_destroy_and_destroy_elements(ready_queue, free);
    queue_destroy_and_destroy_elements(exec_queue, free);
    queue_destroy_and_destroy_elements(block_queue, free);
    queue_destroy_and_destroy_elements(susp_block_queue, free);
    queue_destroy_and_destroy_elements(susp_ready_queue, free);
    queue_destroy_and_destroy_elements(exit_queue, free);
}

//inicializamos los semaforos
void start_semaphores(){

   sem_init (&large_term_semaphore,0,0);
}

//Destruimos los semaforos
void destroy_semaphores(){

    sem_destroy(&large_term_semaphore);
}

//Creamos el PCB
t_PCB *createPCB (int pid){

    t_PCB *newPCB = malloc(sizeof(t_PCB));
    newPCB->PID = pid;
    newPCB->PC = 0;
    newPCB->status = NEW;
    newPCB->instructions = NULL;
    
    // Inicializar las metricas de estado y tiempos
    for(int i = 0; i < ESTADO_CANTIDAD; i++){
        newPCB->ME[i] = 0;
        newPCB->MT[i] = 0;
    }

    newPCB->ME[NEW]++;
    newPCB->cronometro = temporal_create();
    
    return newPCB;
}

//Leemos el archivo de pseudocodigo y lo guardamos en una lista
t_list* read_instructions(char* pseudocode_file) {
    
    printf("DEBUG: Archivo recibido en create_process: %s\n", pseudocode_file);
    
    FILE* f = fopen(pseudocode_file, "r");
    if (f == NULL) {
        printf("Error al abrir el archivo de pseudocódigo");
        return NULL;
    }
    t_list* instructions = list_create();
    char* line = NULL;
    long length = 0;

    while (getline(&line, &length, f) != -1) {
        line[strcspn(line, "\r\n")] = '\0';
        list_add(instructions, strdup(line));
    }

    free(line);
    fclose(f);
    return instructions;
}

//Creacion de un proceso
void create_process(char *pseudocode_file, int process_size, int num_pid){
    
    printf("DEBUG: Archivo recibido en create_process: %s\n", pseudocode_file);
    FILE *file = pseudocode_file;

    logger1 = log_create("kernel.log", "Kernel", 1, LOG_LEVEL_INFO);
    log_info(logger1," Prueba Archivo recibido: %s", file);
    log_info(logger1, "(%d) Se crea el proceso - Estado: NEW", num_pid);
    t_PCB *newPCB = createPCB(num_pid);
    log_info(logger1, "(%d) Paso el primer checkpoint", num_pid);
    newPCB->instructions = read_instructions(file);
    log_info(logger1, "(%d) Paso el segundo checkpoint", num_pid);
    newPCB->size = process_size;
    log_info(logger1, "(%d) El tamaño es", process_size);
    list_add(new_queue, newPCB);
    log_info(logger1, "(%d) Paso el tercer checkpoint", num_pid);
    
    // 1.Crear PCB
    // 2.Verificar si existe el archivo de pseucodigo para ese PCB -> llamar a la memoria
    //Llama a memoria y le pregunta si tiene el archivo de pseudocodigo, le pasa el PID y si existe se lo asocia a ese PID
    // 3.PCB new
    // 4. crear pcb 
    //Despues uso un hilo para el plani a largo plazo, el cual monitorea la cola de NEW para la llegada de un proceso y verificar si se puede ingresar
    //en el corto plazo.
    
    // num_pid++;
}

//Espera del ENTER
void wait_enter(){

    char line[100];

    while (1) {
        printf("Presione ENTER para continuar...\n");

        if (fgets(line, sizeof(line), stdin)) {
            // Si la línea es solo un salto de línea
            if (strcmp(line, "\n") == 0) {
                printf("¡Se presionó ENTER!\n");
                sem_post(&large_term_semaphore);
            } else {
                printf("No se presionó ENTER. Inténtelo nuevamente.\n");
            }
        }
    }
}

//Esperamos el enter y comenzamos con la planificacion
void wait_large_term_init(sem_t *large_term_semaphore) {
   
    pthread_t large_term_wait_thread;
    pthread_create(&large_term_wait_thread, NULL, wait_enter, NULL); 
    pthread_detach(large_term_wait_thread);
    sem_wait(large_term_semaphore); 
    //sem_wait(&large_term_semaphore); 
    while(1) {
      
    printf("Llegamos");

    } 
}

