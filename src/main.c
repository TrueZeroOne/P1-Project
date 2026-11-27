#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "defines.h"
#include "contactCreation.h"
#include "infectionSpread.h"


person* generatePeople(int people,int contacts);
void getInput(int* people, int* contacts, double* beta, int* steps, int* infecded);


int main(void) {

    // Seeding 2 random generators
    int seed = time(NULL);
    printf("Seed:%d\n",seed);
    seed_rand32(seed);
    srand(seed);


    // Defining settings for the simulation
    int people = 6000000, contacts = 14;
    double beta = 0.304;
    int steps = 30, initialInfected = 10;

    //Get input from User
    getInput(&people,&contacts,&beta,&steps, &initialInfected);


    printf("Generating simulation population\n");
    person* peopleArray = generatePeople(people, contacts);
    printf("Population of %d with %d contacts generated\n",people,contacts);

    printf("Seeding initial infection\n");
    seedInfection(peopleArray,contacts,initialInfected);
    printf("\n\e[1;1H\e[2J"); // Used for Clearing the console
    runSimulation(peopleArray, people, contacts, beta, steps);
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

void getInput(int* people, int* contacts, double* beta, int* steps, int* infecded) {
    printf("Standard Settings:\n"
           "People: %d\n"
           "Contacts per Person: %d\n"
           "Steps: %d\n"
           "Beta: %lf\n"
           "Initial infected %d\n",*people,*contacts,*steps,*beta, *infecded);
    printf("Get User input? (Y/n):");
    char userInput;
    scanf(" %c",&userInput);
    if (tolower(userInput) == 'y') {
        printf("Input amount of People:\n");
        scanf("%d",people);
        printf("Input amount of contacts per person:\n");
        scanf("%d",contacts);
        printf("Input amount of steps in simulation:\n");
        scanf("%d",steps);
        printf("Input beta (transmission rate) of disease:\n");
        scanf("%lf",beta);
        printf("Input Initial infectings:\n");
        scanf("%d",infecded);
        return;
    }
    printf("\e[1;1H\e[2J");
    printf("Running standard Settings\n");
}