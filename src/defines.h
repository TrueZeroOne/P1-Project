#include <stdint.h>
#ifndef DEFINES_H
#define DEFINES_H

uint32_t rand32(void);

typedef enum {
    susceptible, infected
} infection_state;

typedef struct person {
    infection_state status;
    int* contacts; // List of contacts
    int* isolations; //List of contacts when in isolation
} person;

void seed_rand32(uint32_t seed);
uint32_t rand32(void);

#endif