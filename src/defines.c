#include <stdint.h>
#include <stdlib.h>
#include "defines.h"

/**
 *
 * This file contains helper functions for the program. it contains a Xorshift based Pseudo Random Number Generator.
 * This is for generating 32-bit unsigned integers higher than 15 bit, which is the highest windows can make.
 *
 */

/**
 * Default seed in case of seed = 0, or no given seed. Seed can not be 0 as there is no way to do bitshifting on 0.
 * The seed was chosen at random using https://numbergenerator.org/ and their 8 digit hexadecimal codes generator.
 * The seed is unsigned to allow the use of the last bit for the number, rather than the sign.
 * The seed is static to carry over between calls of rand32, since the state itself is actively used for the randomization itself.
 */
static uint32_t rngState = 0xBB4E3330U;

/**
 * Checks whether the seed is not zero, in case it is: it changes the seed to the default rng_state
 * @param seed non-signed and non-zero int32 used for randomization
 */
void seedRand32(uint32_t seed) {
    if (seed != 0) {
        rngState = seed;
    }
}

/**
 * Pseudo random 32-bit unsigned integer generator using xorshift, which uses bitwise operations.
 * The math behind the algorithm is taken from George Marsaglia. (https://doi.org/10.18637/jss.v008.i14)
 * The algorithm is not truly random, and some more random exist, but it was chosen for its speed.
 * This is used instead of rand() due to constraints on windows making rand() only give a 15 bit random number.
 * @return a random* value in format uint32_t (standard type unsigned 32-bit integer)
 */
uint32_t rand32(void) {
    uint32_t x = rngState;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return rngState = x;
}

//Returns a random double in [0, 1)
double randomUniform(void) {
    return rand32() / ((double)RAND32_MAX + 1.0);
}