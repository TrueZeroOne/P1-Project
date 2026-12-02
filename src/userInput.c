#include <ctype.h>
#include <stdio.h>

#include "userInput.h"

#include <string.h>

/**
 * Gets input from the user
 * @param amountOfPeople at least 100
 * @param contactsPerPerson at least 1 and less than half the population
 * @param beta between 0 and 1
 * @param gamma between 0 and 1
 * @param steps between 1 and 365
 * @param initialInfected between 1 and population
 */
void getInput(unsigned int* amountOfPeople, unsigned int* contactsPerPerson,
            double* beta, double* gamma,
            unsigned int* steps, unsigned int* initialInfected, unsigned int* usePreventativeMeasures) {
    printf("Standard Settings:\n"
           "Population: %d\n"
           "Contacts per Person: %d\n"
           "Steps (simulation span): %d\n"
           "Transmission rate: %lf\n"
           "Initial infected %d\n",*amountOfPeople,*contactsPerPerson,*steps,*beta, *initialInfected);
    printf("Get user input? (Y/n):");

    // ALL INPUT NEEDS TO BE IDIOT PROOF

    char input[21];
    while (1) {
        fgets(input,20,stdin);
        if (input[0] == '\n') {
            break;
        }
        if (strspn(input,"ynYN") == 1 && strlen(input) == 2) {
            if (tolower(input[0] == 'y')) {
                break;
            }
            if (tolower(input[0]) == 'n') {
                printf("Running standard Settings\n");
                return;
            }
        }
        printf("Bad input, try again\n");
    }

    printf("\nInput amount of People:");
    while (1) {
        fgets(input,20,stdin);
        if (input[0] == '\n') {
            break;
        }
        if (strspn(input,"0123456789") == strlen(input)-1) {
            int temp = 0;
            sscanf(input,"%d",&temp);
            if (temp >= 100) { //Need population of at least 100 people
                *amountOfPeople = temp;
                break;
            }
        }
        printf("\nInput not valid. The population needs to be at least 100. Input amount of People:");
    }

    printf("\nInput amount of contacts per person:");
    while (1) {
        fgets(input,20,stdin);
        if (input[0] == '\n') {
            break;
        }
        if (strspn(input,"0123456789") == strlen(input)-1) {
            int temp = 0;
            sscanf(input,"%d",&temp);
            if (temp > 1 && temp <= (*amountOfPeople/2)-1 && (temp * *amountOfPeople) < 500000000){
                *contactsPerPerson = temp;
                break;
            }
        }
        printf("\nInput not valid. "
               "Contacts per person needs to be more than 1 and less than half of the population."
               "\nInput amount of contacts per person:");
    }

    printf("\nInput amount of steps (days) in simulation:");
    while (1) {
        fgets(input,20,stdin);
        if (input[0] == '\n') {
            break;
        }
        if (strspn(input,"0123456789") == strlen(input)-1) {
            int temp = 0;
            sscanf(input,"%d",&temp);
            if (temp > 0 && temp <= 365){ //Can run for at most a year
                *steps = temp;
                break;
            }
        }
        printf("\nInput not valid. It needs to be between 1 and 365. "
               "Input amount of steps (days) in simulation:");
    }

    printf("\nInput the transmission rate of the disease as a decimal number between 0 and 1:");
    while (1) {
        fgets(input,20,stdin);
        if (input[0] == '\n') {
            break;
        }
        int onlyOneDot = strchr(input,'.') == strrchr(input,'.');
        if (strspn(input,"0123456789.") == strlen(input)-1 && onlyOneDot == 1 ) {
            double temp = 0;
            sscanf(input,"%lf", &temp);
            if (temp > 0 && temp <= 1){ //Between 1 and 100% chance of transmission
                *beta = temp;
                break;
            }
        }
        printf("\nInput not valid. Input the transmission rate of the disease as a decimal number between 0 and 1:");
    }

    printf("\nInput the recovery rate of the disease as a decimal number between 0 and 1:");
    while (1) {
        fgets(input,20,stdin);
        if (input[0] == '\n') {
            break;
        }
        int onlyOneDot = strchr(input,'.') == strrchr(input,'.');
        if (strspn(input,"0123456789.") == strlen(input)-1 && onlyOneDot == 1 ) {
            double temp = 0;
            sscanf(input,"%lf", &temp);
            if (temp > 0 && temp <= 1){ //Between 1 and 100% chance of recovery
                *gamma = temp;
                break;
            }
        }
        printf("\nInput not valid. Input the recovery rate of the disease as a decimal number between 0 and 1:");
    }

    printf("\nInput initial number of infections:");
    while (1) {
        fgets(input,20,stdin);
        if (input[0] == '\n') {
            break;
        }
        if (strspn(input,"0123456789") == strlen(input)-1) {
            int temp = 0;
            sscanf(input,"%d",&temp);
            if (temp > 0 && temp <= *amountOfPeople){ //Can run for at most a year
                *initialInfected = temp;
                break;
            }
        }
        printf("\nInput not valid. It needs to be between 1 and 365. "
               "Input amount of steps (days) in simulation:");
    }
}

