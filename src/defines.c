#include <stdint.h>
#include <stdlib.h>

#include "defines.h"

uint32_t rand32() {
    uint32_t r = 0;
    for (int i = 0; i < 3; i++) {
        // Shift left by 15 bits (since RAND_MAX is at least 2^15 - 1)
        r = (r << 15) | (rand() & 0x7FFF);
    }
    return r;
}
