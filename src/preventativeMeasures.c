
#include "defines.h"
#include "preventativeMeasures.h"

#include <stdlib.h>

double applyHandwashing(double beta, double effectiveness) {
    return beta * (1.0 - effectiveness);
}

double applyMasks(double beta, double effectiveness) {
    return beta * (1.0 - effectiveness);
}

void vaccinatePopulation(person* population, int amountPeople,
                       double vaccinationRate) {

    for (int i = 0; i < amountPeople; i++) {

        if ((double)rand() / ((double)RAND_MAX + 1.0) < vaccinationRate) {
            population[i].vaccinated = 1;
        }
    }
}
