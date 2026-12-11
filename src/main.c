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

int main(void) {
    #ifdef _WIN32
    // Switching shell code page to UTF-8 due to the fact that windows shell does not function with utf-8 characters otherwise.
        system("chcp 65001 > nul");
    #endif
    // Seeding random generator
    seedRand32(time(NULL));

    settings settings;
    // Standard settings for the simulation
    settings.amountOfPeople = 6044000; // Current estimated population of Denmark
    settings.contactsPerPerson = 14; // Average daily contacts a person has, where infection spread is possible
    settings.beta = 0.304; // The transmission rate of the disease, 0.304 being for influenza
    settings.gamma = 0.1; // Recovery rate, i.e percent change of recovering each day
    settings.steps = 30; // Days that the simulation runs
    settings.initialInfected = 10;
    settings.lowerBound = 1; // Lowest amount of days person can be recovered
    settings.upperBound = 14; // Highest amount of days person can be recovered
    // Preventative measures effectiveness
    settings.usePreventativeMeasures = 0;
    settings.vaccinationRate = 0.235; // Percent chance that a person is vaccinated
    settings.vaccineEffectiveness = 0.45; // How much a vaccine lowers the transmission rate (in percent)
    settings.handwashingEffectiveness = 0.11; // How much handwashing lowers transmission rate (in percent)
    settings.maskEffectiveness = 0.47; // How much masks lowers transmission rate (in percent)

    //Get input from User
    getInput(&settings);

    printf("Generating simulation population\n");
    person* peopleArray = makeContacts(settings);
    printf("Population of %d with %d contacts generated\n",settings.amountOfPeople,settings.contactsPerPerson);

    printf("Seeding initial infection\n");
    seedInfection(peopleArray,settings);
    printf("\n\e[1;1H\e[2J"); // Used for Clearing the console
    runSimulation(peopleArray, settings);

    // Makes sure terminal stays open, until the user wishes to close it
    printf("Type 'EXIT' to exit\n");
    char buffer[100];
    do{
        fgets(buffer, 100, stdin);
    } while (strcmp(buffer, "EXIT\n") != 0); // Keeps scanning user input until it find EXIT
    return 0;
}
