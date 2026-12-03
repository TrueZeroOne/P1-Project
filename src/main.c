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
    // Seeding random generator
    unsigned int seed = time(NULL);
    //Seed for debugging (Arbitrary number)
    seed = 0xBB4E3330U;
    printf("Seed:%lu\n",seed);
    seedRand32(seed);


    // Defining settings for the simulation
    unsigned int amountOfPeople = 6000000; // Current estimated population of Denmark
    unsigned int contactsPerPerson = 14; // Average daily contacts a person has, where infection spread is possible
    double beta = 0.304; // The transmission rate of the disease, 0.304 being for influenza
    double gamma = 0.1; // Recovery rate (Expand if necessary)
    unsigned int steps = 30; // Days that the simulation runs
    unsigned int initialInfected = 10;
    unsigned int lowerBound = 1;
    unsigned int upperBound = 14;
    // Preventative measures effectiveness
    double vaccinationRate = 0.50;
    double vaccineEffectiveness = 0.80;
    double handwashingEffectiveness = 0.11;
    double maskEffectiveness = 0.47;

    unsigned int usePreventativeMeasures = 0;

    //Get input from User
    getInput(&amountOfPeople, &contactsPerPerson, &beta, &gamma, &steps, &initialInfected, &usePreventativeMeasures, &lowerBound, &upperBound, &vaccinationRate, &vaccineEffectiveness, &handwashingEffectiveness, &maskEffectiveness);



    printf("Generating simulation population\n");
    int* contactList = makeContacts(amountOfPeople, contactsPerPerson);
    person* peopleArray = makePeople(amountOfPeople, contactsPerPerson, contactList);
    printf("Population of %d with %d contacts generated\n",amountOfPeople,contactsPerPerson);

    printf("Seeding initial infection\n");
    seedInfection(peopleArray,amountOfPeople,initialInfected);
    printf("\n\e[1;1H\e[2J"); // Used for Clearing the console
    runSimulation(peopleArray, amountOfPeople, contactsPerPerson, beta, gamma, handwashingEffectiveness, maskEffectiveness, vaccinationRate, vaccineEffectiveness, steps, usePreventativeMeasures, lowerBound, upperBound);
    return 0;
}
