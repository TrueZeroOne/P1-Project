#include <ctype.h>
#include <stdio.h>
#include <stdint.h>

#include <string.h>
#ifdef _WIN32
    #include <windows.h>
    #define SLEEP_MS(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

#include "defines.h"
#include "userInput.h"

/**
 * Gets input from the user
 * @param settings The standard setting of the simulation
 */
void getInput(settings* settings){

    char buffer[10];
    snprintf(buffer,10,"%d-%d", settings->lowerBound, settings->upperBound);

    printf("╔══════════════════════════════════════╗\n");
    printf("║  "BLUE "SIMULATION SETTINGS" RESET "                 ║\n");
    printf("╠══════════════════════════════════════╣\n");
    printf("║                                      ║\n");
    printf("║  Population:                "BLUE "%-9d" RESET "║\n", settings->amountOfPeople);
    printf("║  Contacts per person:       "BLUE "%-9d" RESET "║\n", settings->contactsPerPerson);
    printf("║  Steps (simulation span):   "BLUE "%-9d" RESET "║\n", settings->steps);
    printf("║  Lower and upper bound:     "BLUE "%-9s" RESET "║\n", buffer);
    printf("║  Transmission rate:         "YELLOW "%-9g" RESET "║\n", settings->beta);
    printf("║  Recovery rate:             "YELLOW "%-9g" RESET "║\n", settings->gamma);
    printf("║  Initial infected:          "RED "%-9d" RESET "║\n", settings->initialInfected);

    if (settings->usePreventativeMeasures) { //Used to print yes/no instead of 1/0
        printf("║  Use preventative measures: "BLUE "Yes      " RESET"║\n");
    }
    else {
        printf("║  Use preventative measures: "RED "No       " RESET "║\n");
    }

    printf("║                                      ║\n");
    printf("╚══════════════════════════════════════╝\n");

    printf("You can always press enter to keep default setting.\n"
                "Do you want to change these settings? (y/N)");

    // All input is safeguarded against invalid input
    char input[21];
    while (1) {

        fgets(input,20,stdin); // Gets first 20 characters from standardinput (console)
        if (input[0] == '\n') { // In case enter is pressed, it runs standard input
            printf("Running standard Settings\n");
            return;
        }
        // strspn returns the length of the string when it finds a non-accepted character
        if (strspn(input,"ynYN") == 1 // Checks that the first character input is y or n
            && strlen(input) == 2) { // The full length of the string is 2 (y/n and /0)
            if (tolower(input[0]) == 'y') {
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
        if (strspn(input,"0123456789") == strlen(input)-1) { // Check that the string only contains numbers
            int temp = 0; // Use temp to always have acces to default in case of bad input
            sscanf(input,"%d",&temp);
            if (temp >= 100) { // Need population of at least 100 people
                settings->amountOfPeople = temp;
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
            if (temp > 1 && temp <= (settings->amountOfPeople/2)-1 && (temp * settings->amountOfPeople) < 500000000){
                settings->contactsPerPerson = temp;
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
            if (temp > 0 && temp <= 365){ // Can run for at most a year
                settings->steps = temp;
                break;
            }
        }
        printf("\nInput not valid. It needs to be between 1 and 365.\n"
               "Input amount of steps (days) in simulation:");
    }

    printf("\nMinimum days after recovery before susceptible again:");
    while (1) {
        fgets(input,20,stdin);
        if (input[0] == '\n') {
            break;
        }
        if (strspn(input,"0123456789") == strlen(input)-1) {
            int temp = 0;
            sscanf(input,"%d",&temp);
            if (temp > 0 && temp <= settings->steps-1){ // more than 0 and less than all steps
                settings->lowerBound = temp;
                break;
            }
        }
        printf("\nInput not valid. It needs to be between 1 and total steps.\n"
                "Minimum days after recovery before susceptible again:");
    }

    printf("\nMaximum days after recovery before susceptible again:");
    while (1) {
        fgets(input,20,stdin);
        if (input[0] == '\n') {
            break;
        }
        if (strspn(input,"0123456789") == strlen(input)-1) {
            int temp = 0;
            sscanf(input,"%d",&temp);
            if (temp > settings->lowerBound && temp <= settings->steps){ // more than lower bound and less than all steps
                settings->upperBound = temp;
                break;
            }
        }
        printf("\nInput not valid. It needs to be between minimum and total steps.\n"
                "\n Maximum days after recovery before susceptible again:");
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
            if (temp > 0 && temp <= 1){ // Between 1 and 100% chance of transmission
                settings->beta = temp;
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
        // Checks that the first and last found . (dot) have the same position (meaning there is at most 1)
        int onlyOneDot = strchr(input,'.') == strrchr(input,'.');
        if (strspn(input,"0123456789.") == strlen(input)-1 && onlyOneDot == 1 ) {
            double temp = 0;
            sscanf(input,"%lf", &temp);
            if (temp > 0 && temp <= 1){ // Between 1 and 100% chance of recovery
                settings->gamma = temp;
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
            if (temp > 0 && temp <= settings->amountOfPeople){
                settings->initialInfected = temp;
                break;
            }
        }
        printf("\nInput not valid. It needs to be between 1 and 365. "
               "Input amount of steps (days) in simulation:");
    }

    printf("\nUse preventative measures? (Y/n):");
    while (1) {

        fgets(input,20,stdin);
        if (input[0] == '\n') { // In case enter is pressed, use standard setting for preventative measures
            printf("Using default preventative measures\n");
            break;
        }
        if (strspn(input,"ynYN") == 1
            && strlen(input) == 2) {
            if (tolower(input[0]) == 'y') {
                settings->usePreventativeMeasures = 1;
                break;

            }
            if (tolower(input[0]) == 'n') {
                printf("Using no preventative measures\n");
                settings->usePreventativeMeasures = 0;
                break;
            }
        }
        printf("Bad input, try again\n");
    }

    if (settings->usePreventativeMeasures) {
        printf("The default for all the following settings is yes\n");

        printf("Enable vaccinations? (Y/n):");
        while (1) {
            fgets(input,20,stdin);
            if (input[0] == '\n') {
                break;
            }
            if (strspn(input,"ynYN") == 1
                && strlen(input) == 2) {
                if (tolower(input[0]) == 'y') {
                    break;

                }
                if (tolower(input[0]) == 'n') {
                    settings->vaccinationRate = 0;
                    settings->vaccineEffectiveness = 0;
                    break;
                }
            }
            printf("Bad input, try again\n");
        }

        printf("Enable heightened handwashing (Y/n):");
        while (1) {
            fgets(input,20,stdin);
            if (input[0] == '\n') {
                break;
            }
            if (strspn(input,"ynYN") == 1
                && strlen(input) == 2) {
                if (tolower(input[0]) == 'y') {
                    break;

                }
                if (tolower(input[0]) == 'n') {
                    settings->handwashingEffectiveness = 0;
                    break;
                }
            }
            printf("Bad input, try again\n");
        }

        printf("Enable mask usage (Y/n):");
        while (1) {
            fgets(input,20,stdin);
            if (input[0] == '\n') {
                break;
            }
            if (strspn(input,"ynYN") == 1
                && strlen(input) == 2) {
                if (tolower(input[0]) == 'y') {
                    break;

                }
                if (tolower(input[0]) == 'n') {
                    settings->maskEffectiveness = 0;
                    break;
                }
            }
            printf("Bad input, try again\n");
        }

        int enableIsolation = 0;
        printf("Enable isolation when infected (Y/n):");
        while (1) {
            fgets(input,20,stdin);
            if (input[0] == '\n') {
                enableIsolation = 1;
                break;
            }
            if (strspn(input,"ynYN") == 1
                && strlen(input) == 2) {
                if (tolower(input[0]) == 'y') {
                    enableIsolation = 1;
                    break;
                }

                if (tolower(input[0]) == 'n') {
                    break;
                }
            }
            printf("Bad input, try again\n");
        }

        if (enableIsolation) {
            printf("\nInput amount of contacts per person when in isolation (default is 4):");
            while (1) {
                fgets(input,20,stdin);
                if (input[0] == '\n') {
                    settings->contactsPerPerson = 4;
                    break;
                }
                if (strspn(input,"0123456789") == strlen(input)-1) {
                    int temp = 0;
                    sscanf(input,"%d",&temp);
                    if (temp > 1 && temp < settings->contactsPerPerson){
                        settings->contactsPerPerson = temp;
                        break;
                    }
                }
                printf("\nInput not valid. Contacts per person when in isolation needs to be:\n"
                       "less than standard contacts per person (default of 14) and more than 1."
                       "\nInput amount of contacts per person:");
            }
        }
    }
}


