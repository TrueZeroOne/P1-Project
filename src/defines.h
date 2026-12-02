#ifndef DEFINES_H
#define DEFINES_H

uint32_t rand32(void);

typedef enum {
    susceptible, infected
} infection_state;

typedef struct person {
    infection_state status;
    int* contacts; // List of contact
    int vaccinated;
} person;

void seed_rand32(uint32_t seed);
uint32_t rand32(void);

#define BOLD "\033[1m"
#define BLUE "\033[38;2;80;160;255m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"

#endif
