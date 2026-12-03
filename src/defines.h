#ifndef DEFINES_H
#define DEFINES_H

uint32_t rand32(void);

#define RAND32_MAX 0xFFFFFFFF

typedef enum {
    susceptible, infected, recovered
} infection_state;

typedef struct {
    int infected;
    int susceptible;
    int recovered;
} InfectionCounts;

typedef struct person {
    infection_state status;
    int immunityLeft; // steps of immunity remaining (only for recovering)
    int* contacts; // Array of contact
    int vaccinated;
} person;

void seedRand32(uint32_t seed);
uint32_t rand32(void);

#define BOLD "\033[1m"
#define BLUE "\033[38;2;80;160;255m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"

#endif
