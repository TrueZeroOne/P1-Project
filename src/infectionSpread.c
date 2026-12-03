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
 * @param out the char array where the output should go.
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
    return rand() / ((double)RAND_MAX + 1.0);
}


/**
 * Infects initialInfected randomly chosen people.
 *
 * @param population array of all people
 * @param amountOfPeople number of people in the array
 * @param initialInfected how many people to infect at time 0
 *
 * Picks are repeated until the chosen person is susceptible, so exactly
 * initialInfected people end up infected. initialInfected must therefore not
 * exceed the number of susceptible people, or the loop never ends.
 */



void seedInfection(person* population, int amountOfPeople, int initialInfected) {
    int placed = 0;
    while (placed < initialInfected) {
        int id = rand32() % amountOfPeople;
        if (population[id].status == susceptible) {  // skip already infected
            population[id].status = infected;
            placed++;
        }
    }
}
/**
 * Returns the number of susceptible people in the population.
 * @param population array of all people
 * @param amountOfPeople number of people in the array
 */
int countSusceptible(const person* population, int amountOfPeople) {
    int count = 0;
    for (int i = 0; i < amountOfPeople; i++) {
        if (population[i].status == susceptible) count++;
    }
    return count;
}

/**
 * Returns the number of infected people in the population.
 * @param population array of all people
 * @param amountOfPeople number of people in the array
 */
int countInfected(const person* population, int amountOfPeople) {
    int count = 0;
    for (int i = 0; i < amountOfPeople; i++) {
        if (population[i].status == infected) count++;
    }
    return count;
}

/**
 * Returns the number of infected people in the population.
 */
int countRecovered(const person* population, int amountOfPeople) {
    int count = 0;
    for (int i = 0; i < amountOfPeople; i++) {
        if (population[i].status == recovered) count++;
    }
    return count;
}

/**
 * Simulates one time step and returns the total number of infected people
 * afterwards.
 *
 *   @param population array of all people
 *   @param amountOfPeople number of people in the array
 *   @param contactsPerPerson length of each person's contacts array
 *   @param beta probability that an infected person infects one susceptible contact during this step (0.0 to 1.0)
 *   @param gamma probability that an infected person recovers and becomes susceptible again (0.0 to 1.0)
 *   @param vaccineEffectiveness modifier for how big the chance is to get infected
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
int stepInfection(person* population, int amountOfPeople,
                  int contactsPerPerson, double beta, double gamma, int lowerBound, int upperBound, double vaccineEffectiveness) {
    // One flag per person, all 0 (calloc zero-initializes)
    char* newlyInfected = calloc(amountOfPeople, sizeof(char));
    char* newlyRecovered = calloc(amountOfPeople, sizeof(char));
    if (newlyInfected == NULL || newlyRecovered == NULL) {
        fprintf(stderr, "out of memory\n");
        exit(EXIT_FAILURE);
    }

    // Phase 1: scan
    for (int i = 0; i < amountOfPeople; i++) {
        if (population[i].status != infected) continue;   // only infected spread

        for (int c = 0; c < contactsPerPerson; c++) {
            int other = population[i].contacts[c];

            if (other < 0) continue;                               // unused contact slot (-1)
            if (population[other].status != susceptible) continue; // nothing to infect
            if (newlyInfected[other]) continue;                    // already hit this step; don't roll again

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
        // count down until person becomes susceptible again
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
    return countInfected(population, amountOfPeople);
}


/**
 * Runs the simulation for a number of steps and prints the start settings,
 * a table of infected and susceptible counts per step, and an overview
 * with the peak. Stops early if there are no infected left.
 *
 * Step 0 is the state before any spreading, i.e. just the seeded people.
 * Call seedInfection() before this function, otherwise nothing will spread.
 * @param population array of all people
 * @param amountOfPeople number of people in the array
 * @param contactsPerPerson length of each person's contacts array
 * @param beta probability that an infected person infects one susceptible contact during this step (0.0 to 1.0)
 * @param gamma probability that an infected person recovers and becomes susceptible again (0.0 to 1.0)
 * @param vaccineEffectiveness modifier for how big the chance is to get infected
 * @param handwashingEffectiveness how effective handwashing is for the population
 * @param maskEffectiveness how effective masks are for the population
 * @param vaccinationRate how big the chance is for a person to get vaccinated
 * @param steps amount of days in the simulation
 * @param usePreventativeMeasures should preventative measures be used?
 */
void runSimulation(person* population, int amountOfPeople,
                   int contactsPerPerson, double beta, double gamma, double handwashingEffectiveness,
                   double maskEffectiveness, double vaccinationRate, double vaccineEffectiveness,
                   int steps, int usePreventativeMeasures, int lowerBound, int upperBound) {

    // applying preventative measures
    if (usePreventativeMeasures) {
        beta = applyHandwashing(beta, handwashingEffectiveness);
        beta = applyMasks(beta, maskEffectiveness);
        vaccinatePopulation(population, amountOfPeople, vaccinationRate);
    }
    char text[32];   // reused for every single formatted number
    char infText[32], susText[32], recText[32];   // for table rows, which need three at once

    // print the starting stats of the epidemic
    printf("╔══════════════════════════════════════╗\n");
    printf("║  "BLUE  "EPIDEMIC START" RESET "                      ║\n");
    printf("╠══════════════════════════════════════╣\n");
    formatNumber(amountOfPeople, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Population:", text);
    formatNumber(steps, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Upper timeframe in days:", text);
    formatNumber(lowerBound, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Lower bound:", text);
    formatNumber(upperBound, text);
    printf("║  %-24s"BLUE"%11s"RESET" ║\n", "Upper bound:", text);
    printf("║  %-24s"YELLOW"%11.1f"RESET" ║\n", "Transmission rate:", beta * 100);
    printf("║  %-24s"YELLOW"%11.1f"RESET" ║\n", "Recovery rate:", gamma * 100);
    formatNumber(countInfected(population, amountOfPeople), text);
    printf("║  %-24s"RED"%11s"RESET" ║\n", "Initial infected:", text);
    printf("╚══════════════════════════════════════╝\n");
    printf("\n");
    // Sleep(1000); //optional delay

    // print the progression of the epidemic
    printf("╔════════════════════════════════════════════════════╗\n");
    printf("║  "BLUE"EPIDEMIC PROGRESSION"RESET"                              ║\n");
    printf("╠══════════╦═════════════╦═════════════╦═════════════╣\n");
    printf("║ "BLUE"%-8s"RESET" ║ "RED"%11s"RESET" ║ "GREEN"%11s"RESET" ║ "YELLOW"%11s"RESET" ║\n",
           "Step", "Infected", "Susceptible", "Recovered");
    printf("╠══════════╬═════════════╬═════════════╣═════════════╣\n");

    formatNumber(countInfected(population, amountOfPeople), infText);
    formatNumber(countSusceptible(population, amountOfPeople), susText);
    formatNumber(countRecovered(population, amountOfPeople), recText);
    printf("║ %-8d ║ %11s ║ %11s ║ %11s ║\n", 0, infText, susText, recText);

    // used in calculating epidemic overview statistics
    int peakInfected = countInfected(population, amountOfPeople);
    int peakStep = 0;
    int lastStep = 0;

    for (int t = 1; t <= steps; t++) {
        int infectedNow = stepInfection(population, amountOfPeople,
                                        contactsPerPerson, beta, gamma, lowerBound, upperBound, vaccineEffectiveness);
        lastStep = t;

        // Sleep(200); //optional delay
        formatNumber(infectedNow, infText);
        formatNumber(countSusceptible(population, amountOfPeople), susText);
        formatNumber(countRecovered(population, amountOfPeople), recText);
        printf("║ %-8d ║ %11s ║ %11s ║ %11s ║\n", t, infText, susText, recText);

        if (infectedNow > peakInfected) {  // new peak infected in step t
            peakInfected = infectedNow;
            peakStep = t;
        }
        if (infectedNow == 0) break; // nothing left to infect, disease died out
    }
    printf("╚══════════╩═════════════╩═════════════╩═════════════╝\n");

    // print final overview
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
    formatNumber(countInfected(population, amountOfPeople), text);
    printf("║  %-24s"RED"%11s"RESET" ║\n", "Infected:", text);
    formatNumber(countSusceptible(population, amountOfPeople), text);
    printf("║  %-24s"GREEN"%11s"RESET" ║\n", "Susceptible:", text);
    formatNumber(countRecovered(population, amountOfPeople), text);
    printf("║  %-24s"YELLOW"%11s"RESET" ║\n", "Recovered", text);
    printf("╚══════════════════════════════════════╝\n");
}