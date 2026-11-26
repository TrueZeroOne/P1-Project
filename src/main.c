#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "defines.h"
#include "contactCreation.h"
#include "infectionSpread.h"


person* generatePeople(int people,int contacts);


int main(void) {

    // Seeding 2 random generators
    int seed = time(NULL);
    seed_rand32(seed);
    srand(seed);

    // Defining settings for the simulation
    int people = 6000000, contacts = 14;
    double beta = 0.304;
    int steps = 30;

    generatePeople(people, contacts);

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