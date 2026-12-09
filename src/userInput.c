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
#include "infectionSpread.h"

int intInput(int* setting, int low, int high);
int doubleInput(double* setting, int low, int high);
int binaryInput(double* setting);

/**
 * Gets input from the user
 * @param settings The standard setting of the simulation
 */
void getInput(settings* settings){
    char text[32];   // Reused for every single formatted number
    printf("\x1b[30m"" 30 black   "  RESET "\x1b[90m" " 90 bright black" RESET "\n");
    printf("\x1b[31m"" 31 red     "  RESET "\x1b[91m" " 91 bright red" RESET "\n");
    printf("\x1b[32m"" 32 green   "  RESET "\x1b[92m" " 92 bright green" RESET "\n");
    printf("\x1b[33m"" 33 yellow  "  RESET "\x1b[93m" " 93 bright yellow" RESET "\n");
    printf("\x1b[34m"" 34 blue    "  RESET "\x1b[94m" " 94 bright blue" RESET "\n");
    printf("\x1b[35m"" 35 magenta "  RESET "\x1b[95m" " 95 bright magenta" RESET "\n");
    printf("\x1b[36m"" 36 cyan    "  RESET "\x1b[96m" " 96 bright cyan" RESET "\n");
    printf("\x1b[37m"" 37 white   "  RESET "\x1b[97m" " 97 bright white" RESET "\n\n\n");














    char buffer[10];
    snprintf(buffer,10,"%d-%d", settings->lowerBound, settings->upperBound);

    text[32];   // Reused for every single formatted number

    printf("╔══════════════════════════════════════╗\n");
    printf("║  "BLUE "SIMULATION SETTINGS" RESET "                 ║\n");
    printf("╠══════════════════════════════════════╣\n");
    printf("║                                      ║\n");
    formatNumber(settings->amountOfPeople, text);
    printf("║  Population:                "BLUE "%-9s" RESET "║\n", text);
    formatNumber(settings->contactsPerPerson, text);
    printf("║  Contacts per person:       "BLUE "%-9s" RESET "║\n", text);
    formatNumber(settings->steps, text);
    printf("║  Steps (simulation span):   "BLUE "%-9s" RESET "║\n", text);
    printf("║  Lower and upper bound:     "BLUE "%-9s" RESET "║\n", buffer);
    printf("║  Transmission rate:         "YELLOW "%-9g" RESET "║\n", settings->beta);
    printf("║  Recovery rate:             "YELLOW "%-9g" RESET "║\n", settings->gamma);
    formatNumber(settings->initialInfected, text);
    printf("║  Initial infected:          "RED "%-9s" RESET "║\n", text);

    if (settings->usePreventativeMeasures) { //Used to print yes/no instead of 1/0
        printf("║  Use preventative measures: "BLUE "Yes      " RESET"║\n");
    }
    else {
        printf("║  Use preventative measures: "RED "No       " RESET "║\n");
    }

    printf("║                                      ║\n");
    printf("╚══════════════════════════════════════╝\n");

    printf("You can always press enter to keep default setting.\n"
                "Do you want run the simulation on these settings?? (Y/n)");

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
            if (tolower(input[0]) == 'n') {
                break;
            }
            if (tolower(input[0]) == 'y') {
                printf("Running standard Settings\n");
                return;
            }
        }
        printf("Bad input, try again\n");
    }

    printf("\nInput amount of People:");
    while (1) {
        if (intInput(&settings->amountOfPeople, 99, 50000000 )) break;
        printf("\nInput not valid. The population needs to be at least 100. Input amount of People:");
    }

    printf("\nInput amount of contacts per person:");
    while (1) {
        if (intInput(&settings->contactsPerPerson, 1, settings->amountOfPeople/2)
            && settings->contactsPerPerson * settings->amountOfPeople <= 500000000) break;
        printf("\nInput not valid. "
               "Contacts per person needs to be more than 1 and less than half of the population."
               "\nInput amount of contacts per person:");
    }

    printf("\nInput amount of steps (days) in simulation:");
    while (1) {
        if (intInput(&settings->steps, 0, 365)) break;
        printf("\nInput not valid. It needs to be between 1 and 365.\n"
               "Input amount of steps (days) in simulation:");
    }

    printf("\nMinimum days after recovery before susceptible again:");
    while (1) {
        if (intInput(&settings->lowerBound, 0, settings->steps-1)) break;
        printf("\nInput not valid. It needs to be between 1 and total steps.\n"
                "Minimum days after recovery before susceptible again:");
    }

    printf("\nMaximum days after recovery before susceptible again:");
    while (1) {
        if (intInput(&settings->upperBound, settings->lowerBound, settings->steps)) break;
        printf("\nInput not valid. It needs to be between minimum and total steps.\n"
                "\n Maximum days after recovery before susceptible again:");
    }

    printf("\nInput the transmission rate of the disease as a decimal number between 0 and 1:");
    while (1) {
        if (doubleInput(&settings->beta, 0, 1)) break;
        printf("\nInput not valid. Input the transmission rate of the disease as a decimal number between 0 and 1:");
    }

    printf("\nInput the recovery rate of the disease as a decimal number between 0 and 1:");
    while (1) {
        if (doubleInput(&settings->gamma, 0, 1)) break;
        printf("\nInput not valid. Input the recovery rate of the disease as a decimal number between 0 and 1:");
    }

    printf("\nInput initial number of infections:");
    while (1) {
        if (intInput(&settings->initialInfected, 0, settings->amountOfPeople)) break;

        printf("\nInput not valid. It needs to be between 1 and 365. "
               "Input amount of steps (days) in simulation:");
    }

    printf("\nUse preventative measures? (y/n):");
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
            if (binaryInput(&settings->vaccinationRate)) break;
            printf("Bad input, try again\n");
        }

        printf("Enable heightened handwashing (Y/n):");
        while (1) {
            if (binaryInput(&settings->handwashingEffectiveness)) break;
            printf("Bad input, try again\n");
        }

        printf("Enable mask usage (Y/n):");
        while (1) {
            if (binaryInput(&settings->maskEffectiveness)) break;
            printf("Bad input, try again\n");
        }

        double enableIsolation = 1;
        printf("Enable isolation when infected (Y/n):");
        while (1) {
            if (binaryInput(&enableIsolation)) break;
            printf("Bad input, try again\n");
        }

        if (enableIsolation) {
            printf("\nInput amount of contacts per person when in isolation (default is 4):");
            while (1) {
                int temp = settings->contactsPerPerson;
                settings->contactsPerPerson = 4;
                if (intInput(&settings->contactsPerPerson, 1, temp)) break;
                printf("\nInput not valid. Contacts per person when in isolation needs to be:\n"
                       "less than standard contacts per person (default of 14) and more than 1."
                       "\nInput amount of contacts per person:");
            }
        }
    }
}

int intInput(int* setting, int low, int high) {
    char input[20];
    fgets(input,20,stdin);
    if (input[0] == '\n') {
        return 1;
    }
    if (strspn(input,"0123456789") == strlen(input)-1) {
        int temp = 0;
        sscanf(input,"%d",&temp);
        if (temp > low && temp <= high){
            *setting = temp;
            return 1;
        }
    }
    return 0;
}

int doubleInput(double* setting, int low, int high) {
    char input[20];
    fgets(input,20,stdin);
    if (input[0] == '\n') {
        return 1;
    }
    int onlyOneDot = strchr(input,'.') == strrchr(input,'.');
    if (strspn(input,"0123456789.") == strlen(input)-1 && onlyOneDot == 1 ) {
        double temp = 0;
        sscanf(input,"%lf", &temp);
        if (temp > low && temp <= high){
            *setting = temp;
            return 1;
        }
    }
}

int binaryInput (double* setting) {
    char input[20];
    fgets(input,20,stdin);
    if (input[0] == '\n') {
        return 1;
    }
    if (strspn(input,"ynYN") == 1
        && strlen(input) == 2) {
        if (tolower(input[0]) == 'y') {
            return 1;
        }

        if (tolower(input[0]) == 'n') {
            *setting = 0;
            return 1;
        }
    }
    return 0;
}


