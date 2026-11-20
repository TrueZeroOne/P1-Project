#include <stdio.h>

void writeToFile(FILE* file, int amountPeople, int contactsPerPerson, int** contacts);
int** makeContacts(int amountPeople, int contactsPerPerson);