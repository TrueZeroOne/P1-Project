#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "defines.h"
#include "contactCreation.h"





void runSimulationGrid();

void generateTxtFile(int people,int contacts);

person* structArrayFromTxt(int people,int contacts);



int main(void) {

    //srand(1);
    srand(time(NULL));

    int people = 100000, contacts = 10;

    structArrayFromTxt(people,contacts);



    //runSimulationGrid();
    return 0;
}

void generateTxtFile(int people,int contacts) {

    int** array = makeContacts(people, contacts);

    FILE *file = fopen("contactsTest.txt", "w");
    writeToFile(file, people, contacts, array);
    fclose(file);

}

person* structArrayFromTxt(int people,int contacts) {

    FILE *readingFile = fopen("contactsTest.txt", "r");

    person* population= createPopulation(readingFile,people,contacts);

    fclose(readingFile);

    return population;
}