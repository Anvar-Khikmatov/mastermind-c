#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>
#include "mastermind_functions.h"

int main(int argc, char* argv[]) {
    
    srand(time(NULL));
    argv_handler(argc, argv);

    return 0;
}
