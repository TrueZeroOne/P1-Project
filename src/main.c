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
void getInput(int* people, int* contacts, double* beta, int* steps, int* infecded, int* usePreventativeMeasures);


int main(void) {
    system("chcp 65001 > nul");

    // Seeding 2 random generators
    int seed = time(NULL);
    printf("Seed:%d\n",seed);
    seed_rand32(seed);
    srand(seed);


    // Defining settings for the simulation
    int people = 6000000, contacts = 14;
    double beta = 0.304;
    int steps = 30, initialInfected = 10;

    // preventative measures effectiveness
    double vaccinationRate = 0.50;
    double vaccineEffectiveness = 0.80;
    double handwashingEffectiveness = 0.11;
    double maskEffectiveness = 0.47;

    int usePreventativeMeasures = 1;

    //Get input from User
    getInput(&people,&contacts,&beta,&steps, &initialInfected, &usePreventativeMeasures);


    printf("Generating simulation population\n");
    person* peopleArray = generatePeople(people, contacts);
    printf("Population of %d with %d contacts generated\n",people,contacts);

    printf("Seeding initial infection\n");
    seedInfection(peopleArray,people,initialInfected);
    printf("\n\e[1;1H\e[2J"); // Used for Clearing the console
    runSimulation(peopleArray, people, contacts, beta, handwashingEffectiveness, maskEffectiveness, vaccinationRate, vaccineEffectiveness, steps, usePreventativeMeasures);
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

void getInput(int* people, int* contacts, double* beta, int* steps, int* infecded, int* usePreventativeMeasures) {
    printf("Standard Settings:\n"
           "People: %d\n"
           "Contacts per Person: %d\n"
           "Steps: %d\n"
           "Beta: %lf\n"
           "Initial infected %d\n",*people,*contacts,*steps,*beta, *infecded);
    printf("Get User input? (Y/n):");

    // ALL INPUT NEEDS TO BE IDIOT PROOF
    do{
        char userInput;
        scanf(" %c",&userInput);
        if (tolower(userInput) == 'y') {
            int valid = 0;
            do {
                *people = 0;
                printf("Input amount of People:\n");
                scanf("%d",people);
                if (*people >= 100) {
                    valid = 1;
                    break;
                }
                while ((getchar()) != '\n') { }
            }while (!valid);

            valid = 0;
            do {
                *contacts = 0;
                printf("Input amount of contacts per person:\n");
                scanf("%d",contacts);
                // Check that contacts per person is less than half of the amount of people and that the amount of stubs is less than 500M
                if (*contacts < (*people/2)-1 && (*contacts * *people) < 500000000){
                    valid = 1;
                    break;
                }
                while ((getchar()) != '\n') { }
            }while (!valid);

            valid = 0;
            do {
                *steps = 0;
                printf("Input amount of steps (days) in simulation:\n");
                scanf("%d",steps);
                if (*steps <= 365){
                    valid = 1;
                    break;
                }
                while ((getchar()) != '\n') { }
            }while (!valid);


            printf("Input beta (transmission rate) of disease:\n");
            scanf("%lf",beta);
            printf("Input Initial infectings:\n");
            scanf("%d",infecded);

            char preventativeInput;
            do {
                printf("Include preventative measures? (Y/n): ");
                scanf(" %c", &preventativeInput);

                if (tolower(preventativeInput) == 'y') {
                    *usePreventativeMeasures = 1;
                    break;
                }
                else if (tolower(preventativeInput) == 'n') {
                    *usePreventativeMeasures = 0;
                    break;
                }
                printf("Bad Input, try Again\n");
            } while (1);
            return;

        }
        else if (tolower(userInput) == 'n') {
            printf("\e[1;1H\e[2J"); //Used to Clear the console
            printf("Running standard Settings\n");
            return;
        }
        printf("Bad Input, try Again\n");

        // clears input buffer by checking leftovers are not \n (new line).
        while ((getchar()) != '\n') { }
    }while (1);
}
