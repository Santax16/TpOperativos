#include <utils/hello.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include "utils/functions.h"

/*
int main(int argc, char* argv[]) {
    saludar("memoria");
    return 0;
}
*/

int main(){
    start_memoria_as_server();
}