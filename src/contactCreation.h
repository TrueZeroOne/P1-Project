#include <stdio.h>

#include "defines.h"

void writeToFile(FILE* file, int amountPeople, int contactsPerPerson, int** contacts);


person* createPopulation(FILE* file, int amountPeople, int contactsPerPerson);
int** makeContacts(int amountPeople, int contactsPerPerson);