#include <stdio.h>
#include <stdlib.h>
#include "infectionSpread.h"
#include "defines.h"
#include <stdint.h>

/*****************************************************************************
 * SI model on a contact network.
 *
 * Every person is either susceptible or infected. There is no recovery, so
 * once infected, a person stays infected.
 *
 * In every time step, each infected person gets one chance to infect each of
 * their susceptible contacts, with probability beta. All new infections found
 * in a step are applied together at the end of the step (synchronous update),
 * so the infection spreads at most one contact "hop" per step.
 *
 * Assumes the population array comes from createPopulation(), i.e. every
 * person has exactly contactsPerPerson entries in their contacts array.
 *****************************************************************************/


/*****************************************************************************
 * Returns a random double in [0, 1).
 *
 * The cast to double matters: rand() / RAND_MAX would be integer division.
 * Adding 1.0 to RAND_MAX makes sure 1.0 itself can never be returned.
 *****************************************************************************/

static double randomUniform(void) {
    return rand32() / ((double)UINT32_MAX + 1.0);
}

/*****************************************************************************
 * Infects initialInfected randomly chosen people.
 *
 * Parameters:
 *   population      - array of all people
 *   amountPeople    - number of people in the array
 *   initialInfected - how many people to infect at time 0
 *
 * Picks are repeated until the chosen person is susceptible, so exactly
 * initialInfected people end up infected. initialInfected must therefore not
 * exceed the number of susceptible people, or the loop never ends.
 *****************************************************************************/

//Reading people from list
int read_people_from_file(people_t people[], int number_of_people){

    people_t *input_people = malloc(1000000 * sizeof(people_t));
    FILE* input_file = fopen("1Mp-14c.txt", "r");

    if (input_file == NULL) {
        printf("Error: could not open file");
        exit (EXIT_FAILURE);
    }

    int count = 0;
//while loop which scans the list. Uses 14 and then the next 14 contacts. Count++
    while (count < number_of_people){
        int result = fscanf(input_file, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d",
            &people[count].contact1, &people[count].contact2, &people[count].contact3, &people[count].contact4,
            &people[count].contact5, &people[count].contact6, &people[count].contact7, &people[count].contact8,
            &people[count].contact9, &people[count].contact10, &people[count].contact11,
            &people[count].contact12, &people[count].contact13, &people[count].contact14);

        if (result != 14){
            break;
        }
        count++;
    }
    fclose(input_file);
    return count;

    return 0;
}



void seedInfection(person* population, int amountPeople, int initialInfected) {
    int placed = 0;
    while (placed < initialInfected) {
        int id = rand32() % amountPeople;
        if (population[id].status == susceptible) {  // skip already infected
            population[id].status = infected;
            placed++;
        }
    }
}


/*****************************************************************************
 * Returns the number of infected people in the population.
 *****************************************************************************/
int countInfected(const person* population, int amountPeople) {
    int count = 0;
    for (int i = 0; i < amountPeople; i++) {
        if (population[i].status == infected) count++;
    }
    return count;
}

/*****************************************************************************
 * Simulates one time step and returns the total number of infected people
 * afterwards.
 *
 * Parameters:
 *   contactsPerperrson - length of each person's contacts array
 *   beta              - probability that an infected person infects one
 *                       susceptible contact during this step (0.0 to 1.0)
 *
 * Works in two phases:
 *   1. Scan:  every infected person tries to infect each susceptible contact.
 *             Successes are only recorded in newlyInfected, not applied.
 *   2. Apply: everyone recorded in newlyInfected becomes infected.
 *
 * Statuses are not changed during the scan. If they were, a person infected
 * early in the loop could infect others later in the same loop, and how far
 * the infection travels in one step would depend on the array order.
 *****************************************************************************/
int stepInfection(person* population, int amountPeople,
                  int contactsPerPerson, double beta) {

    // One flag per person, all 0 (calloc zero-initializes)
    char* newlyInfected = calloc(amountPeople, sizeof(char));
    if (newlyInfected == NULL) {
        fprintf(stderr, "out of memory\n");
        exit(EXIT_FAILURE);
    }

    // Phase 1: scan
    for (int i = 0; i < amountPeople; i++) {
        if (population[i].status != infected) continue;   // only infected spread

        for (int c = 0; c < contactsPerPerson; c++) {
            int other = population[i].contacts[c];

            if (other < 0) continue;                               // unused contact slot (-1)
            if (population[other].status != susceptible) continue; // nothing to infect
            if (newlyInfected[other]) continue;                    // already hit this step; don't roll again

            if (randomUniform() < beta) {
                newlyInfected[other] = 1;
            }
        }
    }

    // Phase 2: apply
    for (int i = 0; i < amountPeople; i++) {
        if (newlyInfected[i]) population[i].status = infected;
    }

    free(newlyInfected);
    return countInfected(population, amountPeople);
}


/*****************************************************************************
 * Runs the simulation for a number of steps and prints the result as CSV
 * (step,infected), which can be redirected to a file and plotted.
 *
 * Step 0 is the state before any spreading, i.e. just the seeded people.
 * Call seedInfection() before this function, otherwise nothing will spread.
 *****************************************************************************/
void runSimulation(person* population, int amountPeople,
                   int contactsPerPerson, double beta, int steps) {
    printf("step,infected\n");
    printf("0,%d\n", countInfected(population, amountPeople));

    for (int t = 1; t <= steps; t++) {
        int infectedNow = stepInfection(population, amountPeople,
                                        contactsPerPerson, beta);
        printf("%d,%d\n", t, infectedNow);
        if (infectedNow == amountPeople) break; // nothing left to infect
    }
}