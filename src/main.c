#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "defines.h"
#include "contactCreation.h"
#include "infectionSpread.h"




void runSimulationGrid();

void generateTxtFile(int people,int contacts);

person* structArrayFromTxt(int people,int contacts);



int main(void) {

    //srand(1);
    srand(time(NULL));

    int people = 1000000, contacts = 14;
    double beta = 0.304;
    int steps = 30;

    //generateTxtFile(people, contacts);

    person* population = structArrayFromTxt(people,contacts);
    printf("Done med indlæsning");

    //
    // seedInfection(population, people, 1);
    // runSimulation(population, people, contacts, beta, steps);
    //
    // //runSimulationGrid();
    return 0;
}


void generateTxtFile(int people,int contacts) {

    int* array = makeContacts(people, contacts);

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