#include "defines.h"
#include <stdio.h>
#include <stdlib.h>

void updateInfected(person* population, int people, int contactsPerPerson, double transmissionRate) {
    // creates array for the specific day, 1 = infected
    int* newlyInfected = calloc(people, sizeof(int));

    // loops through the population
    for (int personNumber = 0; personNumber < people; personNumber++) {
        if (population[personNumber].status == infected) {
            // loops through each persons contacts
            for (int j = 0; j < contactsPerPerson; j++) {
                int contactID = population[personNumber].contacts[j];
                // checks if the contact is susceptible,
                if (population[contactID].status == susceptible) {
                    // udregn om kontakterne smittes, modulo bruges til at give et random tal 0-99
                    int randomNumber = rand() % 100;
                    // ganger transmission rate til at blive et procent tal, hvis det er højere end det random tal smittes kontakten
                    if (randomNumber <= transmissionRate * 100) {
                        newlyInfected[contactID] = 1;
                    }
                }
            }
        }
    }
    // updates the infected population and sets their status to infected
    for (int i = 0; i < people; i++) {
        if (newlyInfected[i]) {
            population[i].status = infected;
        }
    }
    free(newlyInfected);
}

void printPopulation(person* population, int people) {
    // starts with 0 infected and 0 susceptible everyday
    int susceptibleCount = 0;
    int infectedCount = 0;

    // counts how many susceptible and infected there are on the current day, and prints them
    for (int personNumber = 0; personNumber < people; personNumber++) {
        if (population[personNumber].status == susceptible) {
            susceptibleCount++;
        }
        else if (population[personNumber].status == infected) {
            infectedCount++;
        }
    }
    printf("Susceptible: %d\n", susceptibleCount);
    printf("Infected: %d\n", infectedCount);
}


void runSimulation(person* population, int people, int contactsPerPerson, int days, double transmissionRate) {
    // Loops through the days
    for (int day = 0; day < days; day++) {
        printf("Day %d:\n", day + 1);

        updateInfected(population, people, contactsPerPerson, transmissionRate);
        printPopulation(population, people);

        // Checks if there is even one susceptible left
        int anySusceptible = 0;
        for (int personNumber = 0; personNumber < people; personNumber++) {
            if (population[personNumber].status == susceptible) {
                anySusceptible = 1;
                break;
            }
        }
        // Breaks out of the loop if there are no susceptible left
        if (!anySusceptible) {
            break;
        }
    }
}