#ifndef INFECTION_SPREAD_H
#define INFECTION_SPREAD_H
#include "defines.h"

InfectionCounts countPopulation(const person* population, int amountOfPeople);

void seedInfection(person* population, int amountPeople, int initialInfected);
//int countInfected(const person* population, int amountPeople);
InfectionCounts stepInfection(person* population, int amountPeople,
                  int contactsPerPerson, double beta, double gamma, int lowerBound, int upperBound,
                  double vaccineEffectiveness);

void runSimulation(person* population, int amountPeople,
                   int contactsPerPerson, double beta, double gamma, double handwashingEffectiveness,
                   double maskEffectiveness, double vaccinationRate, double vaccineEffectiveness,
                   int steps, int usePreventativeMeasures, int lowerBound, int upperBound);

#endif


