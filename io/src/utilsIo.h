#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <utils/sockets.h>
#include <commons/log.h>
#include <commons/config.h>
#include <commons/string.h>
#include <commons/temporal.h>
#include <utils/structs.h>
#include <utils/utilsClient.h>

void read_configs_io(t_config * config);
void connect_io_kernel(char * ip, char *port);