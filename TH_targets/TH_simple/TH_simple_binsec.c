/* 1. Here include the cryptographic library */
#include "TH_simple.h"
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

#define SIZE 16

/* 2. Inputs for BINSEC symbolic execution */
uint8_t s1[SIZE];    /* Secret input */
uint8_t s2[SIZE];    /* Public input */
size_t n = SIZE;     /* Public length */

int main(void)
{
    /* 3. Call the function under test */
    uint8_t res = TH_variable_time(s1);

    /* 4. If necessary, derive a result from the output of the tested function 
    to prevent the compiler from optimizing the function away (because it's unused) */

    /* 5. Keep the result observable to the compiler */
    exit(res);
}
