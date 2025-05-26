#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <commons/log.h>
#include <commons/config.h>
#include <commons/string.h>
#include <commons/temporal.h>
#include <utils/utilsClient.h>
#include <sys/socket.h>

void read_configs_io(t_config * config);
int connect_io_kernel(char * ip, char *port,char* interface_name);