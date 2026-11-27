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
    system("chcp 65001 > nul");

    //srand(1);
    srand(time(NULL));

    int people = 1000000, contacts = 14;
    double beta = 0.304;
    int steps = 30;


    person* population = structArrayFromTxt(people,contacts);

    if (population==NULL) {
        return EXIT_FAILURE;
    }

    seedInfection(population, people, 1);
    runSimulation(population, people, contacts, beta, steps);

    // freeing the memmory we reserved with malloc in createPopulation()
    for (int i = 0; i < people; i++) {
        free(population[i].contacts);
    }
    free(population);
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

    FILE *readingFile = fopen("1Mp-14c.txt", "r");

    if (readingFile == NULL) {
        printf("Error: could not open file");
        exit(EXIT_FAILURE);
    }
    person* population= createPopulation(readingFile,people,contacts);

    fclose(readingFile);

    return population;
}
