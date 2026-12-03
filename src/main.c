#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "defines.h"
#include "contactCreation.h"
#include "infectionSpread.h"
#include "userInput.h"


person* generatePeople(int people,int contacts);


int main(void) {
    #ifdef _WIN32
        system("chcp 65001 > nul");
    #endif
    // Seeding 2 random generators
    int seed = time(NULL);
    printf("Seed:%d\n",seed);
    seed_rand32(seed);
    srand(seed);


    // Defining settings for the simulation
    int population = 6000000, contactsPerPerson = 14;
    double beta = 0.304, gamma = 0.1;
    int steps = 30, lowerBound = 1, upperBound = 14;
    int initialInfected = 10;

    // preventative measures effectiveness
    double vaccinationRate = 0.50;
    double vaccineEffectiveness = 0.80;
    double handwashingEffectiveness = 0.11;
    double maskEffectiveness = 0.47;

    int usePreventativeMeasures = 1;

    //Get input from User
    getInput(&population, &contactsPerPerson, &beta, &gamma, &steps, &initialInfected, &usePreventativeMeasures, &lowerBound, &upperBound);

    printf("Generating simulation population\n");
    person* peopleArray = generatePeople(population, contactsPerPerson);
    printf("Population of %d with %d contacts generated\n",population,contactsPerPerson);

    printf("Seeding initial infection\n");
    seedInfection(peopleArray,population,initialInfected);
    printf("\n\e[1;1H\e[2J"); // Used for Clearing the console
    runSimulation(peopleArray, population, contactsPerPerson, beta, gamma, handwashingEffectiveness, maskEffectiveness, vaccinationRate, vaccineEffectiveness, steps, usePreventativeMeasures, lowerBound, upperBound);
    return 0;
}

/**
 * Function to generate the array of people
 * @param people The amount of people
 * @param contacts The amount of contacts per person
 * @return Returns the Array of people with their information
 */
person* generatePeople(int people,int contacts) {
    int* contactList = makeContacts(people, contacts);
    return makePeople(people, contacts, contactList);
}