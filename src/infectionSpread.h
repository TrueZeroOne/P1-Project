#ifndef INFECTION_SPREAD_H
#define INFECTION_SPREAD_H

void seedInfection(person* population, int amountOfPeople, int initialInfected);
int countInfected(const person* population, int amountOfPeople);
int stepInfection(person* population, int amountOfPeople, int contactsPerPerson, double beta, double gamma, double vaccineEffectiveness);
void runSimulation(person* population, int amountOfPeople, int contactsPerPerson, double beta, double gamma, double handwashingEffectiveness,
                   double maskEffectiveness, double vaccinationRate, double vaccineEffectiveness, int steps, int usePreventativeMeasures);


#endif
