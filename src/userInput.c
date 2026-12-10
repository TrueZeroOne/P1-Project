#include <ctype.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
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

    printf("╔══════════════════════════════════════╗\n");
    printf("║  "BLUE  "SIMULATION SETTINGS" RESET "                 ║\n");
    printf("╠══════════════════════════════════════╣\n");
    formatNumber(settings->amountOfPeople, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Population:", text);
    formatNumber(settings->contactsPerPerson, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Contacts per person:", text);
    formatNumber(settings->steps, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Upper timeframe in days:", text);
    formatNumber(settings->lowerBound, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Lower bound:", text);
    formatNumber(settings->upperBound, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Upper bound:", text);
    printf("║  %-24s"YELLOW"%10.1f%%"RESET" ║\n", "Transmission rate:", settings->beta * 100);
    printf("║  %-24s"YELLOW"%10.1f%%"RESET" ║\n", "Recovery rate:", settings->gamma * 100);
    formatNumber(settings->initialInfected, text);
    printf("║  %-24s"RED"%11s"RESET" ║\n", "Initial infected:", text);

    if (settings->usePreventativeMeasures) {
        printf("║  %-24s"BLUE"%9s"RESET" ║\n", "Use preventative measures:", "Yes");
    }
    else {
        printf("║  %-24s"RED"%9s"RESET" ║\n", "Use preventative measures:", "No");
    }

    printf("╚══════════════════════════════════════╝\n");


    printf("You can always press enter to keep standard setting.\n"
                "Do you want run the simulation on these settings?? (Y/n)");

    // All input is safeguarded against invalid input
    char input[20];

    while (1) {
        input[19] = '0';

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
        if (input[19] != '0' && input[18] != '\n') {
            while (getchar() != '\n');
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
               "Contacts per person needs to be more than 1 and at most %d"
               "\nInput amount of contacts per person:",(settings->amountOfPeople/2));
    }

    printf("\nInput amount of steps (days) in simulation:");
    while (1) {
        if (intInput(&settings->steps, 1, 365)) break;
        printf("\nInput not valid. It needs to be between 1 and 365.\n"
               "Input amount of steps (days) in simulation:");
    }

    printf("\nMinimum days after recovery before susceptible again:");
    while (1) {
        if (intInput(&settings->lowerBound, -1, settings->steps-1)) break;
        printf("\nInput not valid. It needs to be between 0 and %d.\n"
                "Minimum days after recovery before susceptible again:",settings->steps);
    }

    printf("\nMaximum days after recovery before susceptible again:");
    while (1) {
        if (intInput(&settings->upperBound, settings->lowerBound, settings->steps)) break;
        printf("\nInput not valid. It needs to be between %d and %d.\n"
                "\nMaximum days after recovery before susceptible again:",settings->lowerBound,settings->steps);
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

        printf("\nInput not valid. It needs to be between 0 and %d. "
               "Input initial number of infections:",settings->amountOfPeople);
    }

    printf("\nUse preventative measures? (Y/n):");
    while (1) {
        input[19] = '0';
        fgets(input,20,stdin);
        if (input[0] == '\n') { // In case enter is pressed, enable preventative measures
            settings->usePreventativeMeasures = 1;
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
        if (input[19] != '0' && input[18] != '\n') {
            while (getchar() != '\n');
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
                       "less than %d and more than 1."
                       "\nInput amount of contacts per person:",settings->contactsPerPerson);
            }
        }
    }
}

int intInput(int* setting, int low, int high) {
    char input[20];
    input[19] = '0';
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
    if (input[19] != '0' && input[18] != '\n') {
        while (getchar() != '\n');
    }

    return 0;
}

int doubleInput(double* setting, int low, int high) {
    char input[20];
    input[19] = '0';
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
    if (input[19] != '0' && input[18] != '\n') {
        while (getchar() != '\n');
    }

    return 0;
}

int binaryInput (double* setting) {
    char input[20];
    input[19] = '0';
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
    if (input[19] != '0' && input[18] != '\n') {
        while (getchar() != '\n');
    }
    return 0;
}


