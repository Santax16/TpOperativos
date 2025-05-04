#include <utilsIo.h>

char* ip_kernel;
char* puerto_kernel;
char* log_level;

void read_configs_io (t_config *config){

ip_kernel = config_get_string_value (config,"IP_KERNEL");
puerto_kernel = config_get_string_value (config,"PUERTO_KERNEL");
log_level = config_get_string_value (config,"LOG_LEVEL");

}

int main(int argc, char **argv) {
if (argc != 2) {
    return EXIT_FAILURE;
}



t_config * config = config_create("io.config");
read_configs_io(config);
connect_io_kernel(ip_kernel,puerto_kernel);

}