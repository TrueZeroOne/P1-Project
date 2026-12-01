#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#include "defines.h"
#include "contactCreation.h"
#include "infectionSpread.h"
#include "userInput.h"


person* generatePeople(int people,int contacts);


int main(void) {

    // Seeding 2 random generators
    int seed = time(NULL);
    printf("Seed:%d\n",seed);
    seed_rand32(seed);
    srand(seed);


    // Defining settings for the simulation
    int population = 6000000, contactsPerPerson = 14;
    double beta = 0.304, gamma = 0.1;
    int steps = 30, initialInfected = 10;

    //Get input from User
    getInput(&population, &contactsPerPerson, &beta, &gamma, &steps, &initialInfected);

    system("chcp 65001 > nul"); //Used to display the boxes in output. Placed here so it does not create input echo.


    printf("Generating simulation population\n");
    person* peopleArray = generatePeople(population, contactsPerPerson);
    printf("Population of %d with %d contacts generated\n",population,contactsPerPerson);

    printf("Seeding initial infection\n");
    seedInfection(peopleArray,population,initialInfected);
    printf("\n\e[1;1H\e[2J"); // Used for Clearing the console
    runSimulation(peopleArray, population, contactsPerPerson, beta, steps);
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
    int* isolationList =  makeContacts(people, contacts/3);
    return makePeople(people, contacts, contactList,isolationList);
}
