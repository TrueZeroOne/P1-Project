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

    int seed = 100;
    seed_rand32(seed);
    //int seed = time(NULL);
    srand(seed);
    printf("Seed: %d\n",seed);
    clock_t start = clock();


    int people = 6000000, contacts = 14;
    double beta = 0.304;
    int steps = 30;

    int* contactArray = makeContacts(people, contacts);
    //generateTxtFile(people, contacts);

    person* peopleArray = malloc (sizeof(person) * people);
    for (int contactNumber = 0; contactNumber < people; ++contactNumber) {
        peopleArray[contactNumber].contacts = malloc(sizeof(int)*contacts);
        for (int i = 0; i < contacts; ++i) {
            peopleArray[contactNumber].contacts[i] = contactArray[contactNumber*contacts+i];
        }
    }

    //person* population = structArrayFromTxt(people,contacts);
    //printf("Done med indlæsning");

    //
    // seedInfection(population, people, 1);
    // runSimulation(population, people, contacts, beta, steps);
    //
    // //runSimulationGrid();

    clock_t end = clock();
    double time_taken = (double)(end - start)/CLOCKS_PER_SEC;
    printf("Time taken: %f\n",time_taken);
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

    person* population = createPopulation(readingFile,people,contacts);

    fclose(readingFile);

    return population;
}