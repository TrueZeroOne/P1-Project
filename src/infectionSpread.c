#include <stdio.h>
#include <stdlib.h>
#include "defines.h"

#define TRANSMISSION_RATE 0.304


/********************************************************
 *              Generates a random number               *
 ********************************************************/
static double randomUniform(void) {
    return rand() / ((double)RAND_MAX + 1.0);
}

void seedInfection(person* population, int amountPeople, int initialInfected) {
    int placed = 0;
    while (placed <= initialInfected) {
        int id = rand() % amountPeople;
        if (population[id].status == susceptible) {
            population[id].status = infected;
            placed++;
        }
    }
}
/********************************************************
 *          Counts amount of infected people            *
 ********************************************************/
int countInfected(const person* population, int amountPeople) {
    int count = 0;
    for (int i = 0; i < amountPeople; i++) {
        if (population[i].status == infected) count++;{
        }
    }
    return count;
}

/********************************************************
 *      Allocate, scan and apply infected status        *
 ********************************************************/
int stepInfection(person* population, int amountPeople,
                int contactsPerPerson, double beta) {
    char* newlyInfected = calloc(amountPeople, sizeof(char));
    if (newlyInfected == NULL) {
        fprintf(stderr, "out of memory\n");
        exit(EXIT_FAILURE);
    }

    // phase 2 - scanning
    for (int i = 0; i < amountPeople; i++){
        if (population[i].status != infected) continue;

        for (int c = 0; c < contactsPerPerson; c++) {
            int other = population[i].contacts[c];

            if (other < 0) continue;
            if (population[other].status != susceptible) continue;
            if (newlyInfected[other]) continue;

            if (randomUniform() < beta) {
                newlyInfected[other] = 1;
            }
        }
    }
    // phase 3 - apply
    for (int i = 0; i < amountPeople; i++) {
        if (newlyInfected[i]) population[i].status = infected;
    }

    free(newlyInfected);
    return countInfected(population, amountPeople);
}

/********************************************************
 *             Runs simulation per time unit            *
 ********************************************************/
void runSimulation(person* population, int amountPeople,
                int contactsPerPerson, double beta, int steps) {
    printf("step,infected\n");
    printf("0,%d\n", countInfected(population, amountPeople));

    for (int t = 1; t <= steps; t++) {
        int infectedNow = stepInfection(population, amountPeople,
                                        contactsPerPerson, beta);
        printf("%d,%d\n", t, infectedNow);
    }

}
