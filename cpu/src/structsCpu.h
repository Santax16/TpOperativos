#include <stdio.h>
#include <stdlib.h>
#include <commons/log.h>

extern typedef struct {
    int frame_number;
    int offset;
} t_physical_address;

extern typedef enum {
    VERIFY_INTERRUPT,
    INTERRUPT_RECEIVED,
    INTERRUPT_RESPONSE,
    READ_MEMORY,
    WRITE_MEMORY,
    INIT_PROCESS,
    DUMP_MEMORY,
    EXIT_PROCESS
} t_op_code;

extern typedef struct {
    int page_number;
    int frame_number;
    int pid;
    time_t timestamp;
} t_tlb_entry;

extern typedef struct {
    t_tlb_entry* entries;
    int entries_count;
    int replacement_algorithm;
    int fifo_position;
    t_log* logger;
} t_tlb_general;