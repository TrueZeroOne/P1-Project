#include <stdio.h>
#include <stdlib.h>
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
#include "infectionSpread.h"
#include "preventativeMeasures.h"



/**
 * SIS model on a contact network.
 *
 * Every person is either susceptible or infected. Infected people can recover
 * and become susceptible again, so the spread dies or settles at a steady level.
 *
 * In every time step, each infected person gets one chance to infect each of
 * their susceptible contacts with probability beta, and one chance to recover
 * with probability gamma. All infections and recoveries found in a step are
 * applied together at the end of the step (synchronous update),
 * so the infection spreads at most one contact "hop" per step.
 *
 * Assumes the population array comes from makePopulation(), i.e. every
 * person has exactly contactsPerPerson entries in their contacts array.
 */



/**
 * Writes n into out with thousands separators, e.g. 6000000 -> "6,000,000".
 * out must have room for at least 32 characters.
 * @param n The number to be formatted
 * @param out The char array where the output should go.
 */
static void formatNumber(long n, char* out) {
    char digits[32];
    snprintf(digits, sizeof digits, "%ld", n);
    int len = (int)strlen(digits);

    int pos = 0;
    for (int i = 0; i < len; i++) {
        // A comma goes before every group of 3 digits counted from the right
        if (i > 0 && digits[i - 1] != '-' && (len - i) % 3 == 0) out[pos++] = ',';
        out[pos++] = digits[i];
    }
    out[pos] = '\0';
}

/**
 * Returns a random double in [0, 1).
 *
 * The cast to double matters: rand() / RAND_MAX would be integer division.
 * Adding 1.0 to RAND_MAX makes sure 1.0 itself can never be returned.
 */
static double randomUniform(void) {
    return rand32() / ((double)RAND32_MAX + 1.0);
}


/**
 * Infects initialInfected randomly chosen people.
 *
 * @param population Array of all people
 * @param amountOfPeople Number of people in the array
 * @param initialInfected How many people to infect at time 0
 *
 * Picks are repeated until the chosen person is susceptible, so exactly
 * initialInfected people end up infected. initialInfected must therefore not
 * exceed the number of susceptible people, or the loop never ends.
 */
void seedInfection(person* population, int amountOfPeople, int initialInfected) {
    int placed = 0;
    while (placed < initialInfected) {
        int id = rand32() % amountOfPeople;
        if (population[id].status == susceptible) {  // Skip already infected
            population[id].status = infected;
            placed++;
        }
    }
}


/**
 * Returns the number of infected people, susceptible people and recovered people in the population in one function.
 * @param population Array of all people
 * @param amountOfPeople Number of people in the array
 */
InfectionCounts countPopulation(const person* population, int amountOfPeople) {
    InfectionCounts counts = {0, 0, 0};

    for (int i = 0; i < amountOfPeople; i++) {
        if (population[i].status == infected) {
            counts.infected++;
        }
        else if (population[i].status == susceptible) {
            counts.susceptible++;
        }
        else if (population[i].status == recovered) {
            counts.recovered++;
        }
    }

    return counts;
}


/**
 * Simulates one time step and returns the total number of infected people
 * afterwards.
 *
 *   @param population Array of all people
 *   @param amountOfPeople Number of people in the array
 *   @param contactsPerPerson Length of each person's contacts array
 *   @param beta Probability that an infected person infects one susceptible contact during this step (0.0 to 1.0)
 *   @param gamma Probability that an infected person recovers and becomes susceptible again (0.0 to 1.0)
 *   @param vaccineEffectiveness Modifier for how big the chance is to get infected
 *
 * Works in two phases:
 *   1. Scan:  Every infected person tries to infect each susceptible contact
 *             and rolls once for recovery. Results are recorded in newlyInfected
 *             and newlyRecovered, not applied.
 *   2. Apply: newlyInfected people become infected, newlyRecovered people
 *              become susceptible.
 *
 * Statuses are not changed during the scan. If they were, a person infected
 * early in the loop could infect others later in the same loop, and how far
 * the infection travels in one step would depend on the array order.
 */
InfectionCounts stepInfection(person* population, int amountOfPeople, int contactsPerPerson, double beta, double gamma,
                              int lowerBound, int upperBound, double vaccineEffectiveness) {
    // One flag per person, all 0 (calloc zero-initializes)
    char* newlyInfected = calloc(amountOfPeople, sizeof(char));
    char* newlyRecovered = calloc(amountOfPeople, sizeof(char));
    if (newlyInfected == NULL || newlyRecovered == NULL) {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }

    // Phase 1: scan
    for (int i = 0; i < amountOfPeople; i++) {
        if (population[i].status != infected) continue;   // only infected spread

        for (int c = 0; c < contactsPerPerson; c++) {
            int other = population[i].contacts[c];

            if (other < 0) continue;                               // Unused contact slot (-1)
            if (population[other].status != susceptible) continue; // Nothing to infect
            if (newlyInfected[other]) continue;                    // Already hit this step; don't roll again

            double infectionChance = beta;

            if (population[other].vaccinated) {
                infectionChance *= (1.0 - vaccineEffectiveness);
            }

            if (randomUniform() < infectionChance) {
                newlyInfected[other] = 1;
            }
        }
        if (randomUniform() < gamma) newlyRecovered[i] = 1;
    }

    // Phase 2: apply
    for (int i = 0; i < amountOfPeople; i++) {
        // Count down until person becomes susceptible again
        if (population[i].status == recovered) {
            population[i].immunityLeft = population[i].immunityLeft -1;
            if (population[i].immunityLeft <= 0) population[i].status = susceptible;
        } else if (newlyInfected[i]) {
            population[i].status = infected;
        } else if (newlyRecovered[i]) {
            int immunitySteps = rand32() % (upperBound - lowerBound + 1) + lowerBound;
            if (immunitySteps > 0) {
                population[i].status = recovered;
                population[i].immunityLeft = immunitySteps;
            } else {
                population[i].status = susceptible;
            }
        }
    }

    free(newlyInfected);
    free(newlyRecovered);
    return countPopulation(population, amountOfPeople);
}


/**
 * Runs the simulation for a number of steps and prints the start settings,
 * a table of infected and susceptible counts per step, and an overview
 * with the peak. Stops early if there are no infected left.
 * Step 0 is the state before any spreading, i.e. just the seeded people.
 * Call seedInfection() before this function, otherwise nothing will spread.
 * @param population Array of all people
 * @param amountOfPeople Number of people in the array
 * @param contactsPerPerson Length of each person's contacts array
 * @param beta Probability that an infected person infects one susceptible contact during this step (0.0 to 1.0)
 * @param gamma Probability that an infected person recovers and becomes susceptible again (0.0 to 1.0)
 * @param vaccineEffectiveness Modifier for how big the chance is to get infected
 * @param handwashingEffectiveness How effective handwashing is for the population
 * @param maskEffectiveness How effective masks are for the population
 * @param vaccinationRate How big the chance is for a person to get vaccinated
 * @param steps Amount of days in the simulation
 * @param usePreventativeMeasures Should preventative measures be used?
 */
void runSimulation(person* population, int amountOfPeople,
                   int contactsPerPerson, double beta, double gamma, double handwashingEffectiveness,
                   double maskEffectiveness, double vaccinationRate, double vaccineEffectiveness,
                   int steps, int usePreventativeMeasures, int lowerBound, int upperBound) {

    // Getting the simulated number
    InfectionCounts counts = countPopulation(population, amountOfPeople);
    // Applying preventative measures
    if (usePreventativeMeasures) {
        beta = applyHandwashing(beta, handwashingEffectiveness);
        beta = applyMasks(beta, maskEffectiveness);
        vaccinatePopulation(population, amountOfPeople, vaccinationRate);
    }
    char text[32];   // Reused for every single formatted number
    char infText[32], susText[32], recText[32];   // For table rows, which need three at once

    // Print the starting stats of the epidemic
    printf("╔══════════════════════════════════════╗\n");
    printf("║  "BLUE  "EPIDEMIC START" RESET "                      ║\n");
    printf("╠══════════════════════════════════════╣\n");
    formatNumber(amountOfPeople, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Population:", text);
    formatNumber(contactsPerPerson, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Contacts per person:", text);
    formatNumber(steps, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Upper timeframe in days:", text);
    formatNumber(lowerBound, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Lower bound:", text);
    formatNumber(upperBound, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Upper bound:", text);
    printf("║  %-24s"YELLOW"%11.1f"RESET" ║\n", "Transmission rate:", beta * 100);
    printf("║  %-24s"YELLOW"%11.1f"RESET" ║\n", "Recovery rate:", gamma * 100);
    formatNumber(counts.infected, text);
    printf("║  %-24s"RED"%11s"RESET" ║\n", "Initial infected:", text);

    // Only print whether each preventative measure is enables if usePreventative measures is true
    if (usePreventativeMeasures) {
        printf("║  %-24s"BLUE"%9s"RESET" ║\n", "Use preventative measures:", "Yes");

        if (!vaccinationRate) {
            printf("║  %-24s"RED"%11s"RESET" ║\n", "Enabled vaccination:", "No");
        }
        else {
            printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Enabled vaccination:", "Yes");
        }

        if (!handwashingEffectiveness) {
            printf("║  %-24s"RED"%4s"RESET" ║\n", "Enabled heightened handwashing:", "No");
        }
        else {
            printf("║  %-24s"BLUE"%4s"RESET" ║\n", "Enabled heightened handwashing:", "Yes");
        }

        if (!maskEffectiveness) {
            printf("║  %-24s"RED"%11s"RESET" ║\n", "Enabled mask usage:", "No");
        }
        else {
            printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Enabled mask usage:", "Yes");
        }

    }
    else {
        printf("║  %-24s"RED"%9s"RESET" ║\n", "Use preventative measures:", "No");
    }

    printf("╚══════════════════════════════════════╝\n");
    printf("\n");
    SLEEP_MS(2000); // 2 second delay to see settings

    // Print the progression of the epidemic
    printf("╔════════════════════════════════════════════════════╗\n");
    printf("║  "BLUE"EPIDEMIC PROGRESSION"RESET"                              ║\n");
    printf("╠══════════╦═════════════╦═════════════╦═════════════╣\n");
    printf("║ "BLUE"%-8s"RESET" ║ "RED"%11s"RESET" ║ "GREEN"%11s"RESET" ║ "YELLOW"%11s"RESET" ║\n",
           "Step", "Infected", "Susceptible", "Recovered");
    printf("╠══════════╬═════════════╬═════════════╬═════════════╣\n");

    formatNumber(counts.infected, infText);
    formatNumber(counts.susceptible, susText);
    formatNumber(counts.recovered, recText);
    printf("║ %-8d ║ %11s ║ %11s ║ %11s ║\n", 0, infText, susText, recText);

    // Used in calculating epidemic overview statistics
    int peakInfected = counts.infected;
    int peakStep = 0;
    int lastStep = 0;

    for (int t = 1; t <= steps; t++) {
        counts = stepInfection(population, amountOfPeople, contactsPerPerson, beta, gamma, lowerBound, upperBound,
                               vaccineEffectiveness);
        lastStep = t;

        SLEEP_MS(200); // Short delay
        formatNumber(counts.infected, infText);
        formatNumber(counts.susceptible, susText);
        formatNumber(counts.recovered, recText);
        printf("║ %-8d ║ %11s ║ %11s ║ %11s ║\n", t, infText, susText, recText);

        if (counts.infected > peakInfected) {  // New peak infected in step t
            peakInfected = counts.infected;
            peakStep = t;
        }
        if (counts.infected == 0) break; // Nothing left to infect, disease died out
    }
    printf("╚══════════╩═════════════╩═════════════╩═════════════╝\n");

    // Print final overview
    printf("\n");
    printf("╔══════════════════════════════════════╗\n");
    printf("║  "BLUE  "EPIDEMIC OVERVIEW" RESET "                   ║\n");
    printf("╠══════════════════════════════════════╣\n");
    formatNumber(lastStep, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Days taken:", text);
    formatNumber(peakInfected, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Peak infected:", text);
    formatNumber(peakStep, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Peak on day:", text);
    formatNumber(counts.infected, text);
    printf("║  %-24s"RED"%11s"RESET" ║\n", "Infected:", text);
    formatNumber(counts.susceptible, text);
    printf("║  %-24s"GREEN"%11s"RESET" ║\n", "Susceptible:", text);
    formatNumber(counts.recovered, text);
    printf("║  %-24s"YELLOW"%11s"RESET" ║\n", "Recovered", text);
    printf("╚══════════════════════════════════════╝\n");
}