#include <ctype.h>
#include <stdio.h>

#include "userInput.h"

/**
 * Gets input from the user
 * @param population at least 100
 * @param contacts at least 1 and less than half the population
 * @param beta between 0 and 1
 * @param steps between 1 and 365
 * @param infected between 1 and population
 */
void getInput(int* population, int* contacts, double* beta, double* gamma,
            int* steps, int* lowerBound, int* upperBound, int* infected) {
    printf("Standard Settings:\n"
           "Population: %d\n"
           "Contacts per Person: %d\n"
           "Steps (simulation span): %d\n"
           "Lower and upper bound: %d-%d\n"
           "Transmission rate: %lf\n"
           "Recovery rate: %lf\n"
           "Initial infected %d\n",*population,*contacts,*steps,*lowerBound,*upperBound,*beta,*gamma,*infected);
    printf("Get user input? (Y/n):");

    // ALL INPUT NEEDS TO BE IDIOT PROOF
    do{
        char userInput;
        scanf(" %c",&userInput);
        if (tolower(userInput) == 'y') {

            int valid = 0;
            printf("\nInput amount of People:");
            do {
                *population = 0; //if people is not changed (not valid char input)

                scanf("%d",population);
                while (getchar() != '\n'){} //Clears input buffer
                if (*population >= 100) { //Need population of at least 100 people
                    valid = 1;
                    break;
                }
                else {
                    printf("\nInput not valid. The population needs to be at least 100. Input amount of People:");
                }
            }while (!valid);

            valid = 0;
            printf("\nInput amount of contacts per person:");
            do {
                *contacts = 0;
                scanf("%d",contacts);
                while ((getchar()) != '\n'){}
                // Check that contacts per person is less than half of the amount of people and that the amount of stubs is less than 500M
                if (*contacts > 1 && *contacts <= (*population/2)-1 && (*contacts * *population) < 500000000){
                    valid = 1;
                    break;
                }
                else {
                    printf("\nInput not valid. Contacts per person needs to be more than 1 and less than half of the population.\nInput amount of contacts per person:");
                }
            }while (!valid);

            valid = 0;
            printf("\nInput amount of steps (days) in simulation:");
            do {
                *steps = 0;
                scanf("%d",steps);
                while ((getchar()) != '\n'){}
                if (*steps > 0 && *steps <= 365){ //Can run for at most a year
                    valid = 1;
                    break;
                }
                else {
                    printf("\nInput not valid. It needs to be between 1 and 365. Input amount of steps (days) in simulation:");
                }
            }while (!valid);

            valid = 0;
            printf("\nInput lower bound:");
            do {
                *lowerBound = 0;
                scanf("%d",lowerBound);
                while ((getchar()) != '\n'){}
                if (*lowerBound > 0 && *lowerBound <= 365){
                    valid = 1;
                    break;
                }
                else {
                    printf("\nInput not valid. It needs to be between 1 and 365. Input amount of steps (days) in simulation:");
                }
            }while (!valid);

            valid = 0;
            printf("\nInput upper bound:");
            do {
                *upperBound = 0;
                scanf("%d",upperBound);
                while ((getchar()) != '\n'){}
                if (*upperBound > *lowerBound && *upperBound <= 365){
                    valid = 1;
                    break;
                }
                else {
                    printf("\nInput not valid. It needs to be higher than lower bound and lower than 365. Input amount of steps (days) in simulation:");
                }
            }while (!valid);

            valid = 0;
            printf("\nInput the transmission rate of the disease as a decimal number between 0 and 1:");
            do {
                *beta = 0;
                scanf("%lf",beta);
                while ((getchar()) != '\n'){}
                if (*beta > 0 && *beta <= 1){ //Between 1 and 100% chance of transmission
                    valid = 1;
                    break;
                }
                else {
                    printf("\nInput not valid. Input the transmission rate of the disease as a decimal number between 0 and 1:");
                }
            }while (!valid);

            valid = 0;
            printf("\nInput the recovery rate of the disease as a decimal number between 0 and 1:");
            do {
                *gamma = 0;
                scanf("%lf",gamma);
                while ((getchar()) != '\n'){}
                if (*gamma > 0 && *gamma <= 1){ //Between 1 and 100% chance of transmission
                    valid = 1;
                    break;
                }
                else {
                    printf("\nInput not valid. Input the recovery rate of the disease as a decimal number between 0 and 1:");
                }
            }while (!valid);

            valid = 0;
            printf("\nInput initial number of infections:");
            do {
                *infected = 0;
                scanf("%d",infected);
                while ((getchar()) != '\n'){}
                if (*infected > 0 && *infected <= *population){ //At least one infected, at most the whole population
                    valid = 1;
                    break;
                }
                else {
                    printf("\nInput not valid. Initial infected has to be at least 1, and not more than the population.\nInput initial number of infections:");
                }
            }while (!valid);

            return;
        }
        else if (tolower(userInput) == 'n') {
            //printf("\e[1;1H\e[2J"); //Used to Clear the console
            printf("Running standard Settings\n");
            return;
        }
        printf("Bad input, try again\n");

        // clears input buffer by checking leftovers are not \n (new line).
        while ((getchar()) != '\n') { }
    }while (1);
}
