#include <stdint.h>
#include <stdlib.h>
#include "defines.h"

/****************************************************************************************
 * Function for making a 32 bit random number.
 * Runs trough 3 times generating 15 bit random shifting it 15 bits left
 * Then adding the 15 random bits to the first 15 bits of r.
 * Bitwise AND rand with 15 1s to make sure that this works on linux and mac as well
 ****************************************************************************************/
// uint32_t rand32() {
//     uint32_t r = 0;
//     for (int i = 0; i < 3; i++) {
//         // Shift left by 15 bits (since RAND_MAX is at least 2^15 - 1)
//         r = (r << 15) | (rand() & 0x7FFF);
//     }
//     return r;
// }

// Use _Thread_local (C11+) so each thread gets its own independent state
// without mutex overhead. Fall back to standard static if using C99.
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
static _Thread_local uint32_t rng_state = 2463534242U;
#else
static uint32_t rng_state = 2463534242U;
#endif

// Optional: Call this once to seed it with something non-zero
void seed_rand32(uint32_t seed) {
    if (seed != 0) {
        rng_state = seed;
    }
}

uint32_t rand32(void) {
    uint32_t x = rng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return rng_state = x;
}
