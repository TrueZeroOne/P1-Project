#ifndef DEFINES_H
#define DEFINES_H

typedef enum {
    susceptible, infected
} infection_state;

typedef struct person {
    infection_state status;
    int* contacts; // List of contact
} person;

// uint32_t rand32();

void seed_rand32(uint32_t seed);
uint32_t rand32(void);

#endif