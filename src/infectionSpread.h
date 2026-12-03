#ifndef INFECTION_SPREAD_H
#define INFECTION_SPREAD_H

typedef struct {
    int contact1;
    int contact2;
    int contact3;
    int contact4;
    int contact5;
    int contact6;
    int contact7;
    int contact8;
    int contact9;
    int contact10;
    int contact11;
    int contact12;
    int contact13;
    int contact14;
} people_t;

int read_people_from_file(people_t people[], int number_of_people);

void seedInfection(person* population, int amountPeople, int initialInfected);
int countInfected(const person* population, int amountPeople);
int stepInfection(person* population, int amountPeople,
                  int contactsPerPerson, double beta, double gamma, int lowerBound, int upperBound, double vaccineEffectiveness);
void runSimulation(person* population, int amountPeople,
                   int contactsPerPerson, double beta, double handwashingEffectiveness,
                   double maskEffectiveness, double vaccinationRate, double vaccineEffectiveness,
                   int steps, int usePreventativeMeasures, int lowerBound, int upperBound);

#endif
