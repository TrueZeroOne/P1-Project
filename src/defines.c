#include <stdint.h>
#include <stdlib.h>

#include "defines.h"

/****************************************************************************************
 * Function for making a 32 bit random number.
 * Runs trough 3 times generating 15 bit random shifting it 15 bits left
 * Then adding the 15 random bits to the first 15 bits of r.
 * Bitwise AND rand with 15 1s to make sure that this works on linux and mac as well
 ****************************************************************************************/
uint32_t rand32() {
    uint32_t r = 0;
    for (int i = 0; i < 3; i++) {
        // Shift left by 15 bits (since RAND_MAX is at least 2^15 - 1)
        r = (r << 15) | (rand() & 0x7FFF);
    }
    return r;
}
