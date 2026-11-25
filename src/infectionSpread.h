#ifndef INFECTION_SPREAD_H
#define INFECTION_SPREAD_H

#include <stdio.h>
#include "defines.h"

typedef struct {
    int person_nr;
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

int read_people_from_file(people_t people[], int number_of_people, FILE *fp);

void seedInfection(person* population, int amountPeople, int initialInfected);
int countInfected(const person* population, int amountPeople);
int stepInfection(person* population, int amountPeople,
                int contactsPerPerson, double beta);
void runSimulation(person* population, int amountPeople,
                int contactsPerPerson, double beta, int steps);


#endif