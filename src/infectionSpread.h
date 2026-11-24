#ifndef INFECTION_SPREAD_H
#define INFECTION_SPREAD_H

#include "defines.h"

void seedInfection(person* population, int amountPeople, int initialInfected);
int countInfected(const person* population, int amountPeople);
int stepInfection(person* population, int amountPeople,
                int contactsPerPerson, double beta);
void runSimulation(person* population, int amountPeople,
                int contactsPerPerson, double beta, int steps);


#endif