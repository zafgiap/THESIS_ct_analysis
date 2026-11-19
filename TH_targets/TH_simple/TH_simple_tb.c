#include "TH_simple.h"
#include <stdint.h>
#include <stdio.h>

/* ---- edit these ---- */
static uint8_t input    = 0x00;
static uint8_t expected = 0;
/* -------------------- */

int main(void)
{
    uint8_t got = TH_variable_time(&input);

    printf("input    = 0x%02X\n", input);
    printf("output   = %u\n", got);
    printf("expected = %u\n", expected);
    printf("%s\n", got == expected ? "PASS" : "FAIL");

    return got != expected;     /* 0 = PASS, 1 = FAIL */
}
