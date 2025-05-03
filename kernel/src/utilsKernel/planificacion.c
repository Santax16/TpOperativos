#include <utilsKernel/planificacion.h>

t_log * logger1;
//Colas que vamos a usar
t_list new_queue;
t_queue ready_queue;
t_queue exec_queue;
t_queue block_queue;
t_queue susp_block_queue;
t_queue susp_ready_queue;
t_queue exit_queue;


void create_process(char *pseudocode_file, int process_size, int num_pid){

    // 1.Crear PCB
    log_info(logger1, "(%d) Se crea el proceso - Estado: NEW", num_pid);
    t_PCB *PCBNuevo = createPCB();
    
    // 2.Verificar si existe el archivo de pseucodigo para ese PCB -> llamar a la memoria
      
    //Llama a memoria y le pregunta si tiene el archivo de pseudocodigo, le pasa el PID y si existe se lo asocia a ese PID
    
    // 3.PSB new
    // 4. crear pcb 
    //Despues uso un hilo para el plani a largo plazo, el cual monitorea la cola de NEW para la llegada de un proceso y verificar si se puede ingresar
    //en el corto plazo. 
}
    
/*
    void iniciar_proceso(char *path){
    log_info(logger, "Se crea el proceso del path %s, PID <%d> en NEW", path, PID);
    enviar_instrucciones_memoria(path, PID);
    t_PCB *new_PCB = crear_PCB(PID);

    pthread_mutex_lock(&sem_q_new);
    list_add(lista_new, new_PCB);
    pthread_mutex_unlock(&sem_q_new);

    PID++; 
*/

