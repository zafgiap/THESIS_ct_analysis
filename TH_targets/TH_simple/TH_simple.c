#include "TH_simple.h"
#include <stdint.h>
#include <unistd.h>

uint8_t TH_variable_time(uint8_t *data){

    if (*data == 0x00)          // Force an instant finish for fixed inputs
        return 0;
    else{                       // Force a wait for random input data
        usleep(10);
        return 1;
    }

}