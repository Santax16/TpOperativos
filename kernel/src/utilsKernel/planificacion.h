#include <utilsKernel/PCB.h>
#include <commons/collections/queue.h>
#include <commons/collections/dictionary.h>
#include <commons/collections/list.h>
#include <utils/log.h>
#include <semaphore.h>

void create_process(char *pseudocode_file, int process_size, int num_pid);
void start_queues();