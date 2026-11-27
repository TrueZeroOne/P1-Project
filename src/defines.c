#include <stdint.h>
#include <stdlib.h>
#include "defines.h"


/**
 * Default seed in case of seed = 0, or no given seed.
 * The seed was chosen at random using https://numbergenerator.org/ and their 8 digit hexadecimal codes generator.
 * The seed is unsigned to allow the use of the last bit for the number, rather than the sign.
 * The seed is static to carry over between calls of rand32, since the state itself is actively used for the randomization itself.
 */
static uint32_t rng_state = 0xBB4E3330U;

/**
 * Checks whether the seed is not zero, in case it is: it changes the seed to the default rng_state
 * @param seed non-signed and non-zero int32 used for randomization
 */
void seed_rand32(uint32_t seed) {
    if (seed != 0) {
        rng_state = seed;
    }
}

/**
 * Pseudo random 32-bit unsigned integer generator using xorshift, which uses bitwise operations.
 * The algorithm is not truly random, and some more random exist, but it was chosen for its speed.
 * @return a random* value in format uint32_t (standard type unsigned 32-bit integer)
 */
uint32_t rand32(void) {
    uint32_t x = rng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return rng_state = x;
}
