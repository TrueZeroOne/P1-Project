#include <stdlib.h>
#include <stdint.h>

#include "defines.h"
#include "preventativeMeasures.h"

/**
 * Reduces the transmission rate (beta) based on how effective handwashing is at preventing the spread of infection.
 * @param beta Transmission rate, between 0 and 1
 * @param effectiveness Effectiveness of heightened handwasing, between 0 and 1
 * @return
 */
double applyHandwashing(double beta, double effectiveness) {
    return beta * (1.0 - effectiveness);
}

/**
 * Reduces the transmission rate (beta) based on the effectiveness of masks in preventing the transmission of infection.
 * @param beta Transmission rate, between 0 and 1
 * @param effectiveness Effectiveness of using masks, between 0 and 1
 * @return
 */
double applyMasks(double beta, double effectiveness) {
    return beta * (1.0 - effectiveness);
}


/**
 * Vaccinates individuals in the population based on the given vaccination rate.
 * Each unvaccinated individual has an independent probability of being vaccinated.
 * @param population Array of all people
 * @param amountOfPeople Number of people in the array
 * @param vaccinationRate Change of people being vaccinated, between 0 and 1
 */
void vaccinatePopulation(person* population, int amountOfPeople,
                         double vaccinationRate) {

    // Check that the vaccination rate is within the valid range.
    if (vaccinationRate < 0.0 || vaccinationRate > 1.0) {
        return;
    }

    // Loop through every individual in the population.
    for (int i = 0; i < amountOfPeople; i++) {

        // Generate a random number between 0.0 and 1.0.
        // This determines whether the individual is selected for vaccination.
        double randomNumber = (double)rand32() / ((double)RAND32_MAX + 1.0);

        // Only vaccinate individuals who have not already been vaccinated.
        if (population[i].vaccinated == 0 && randomNumber < vaccinationRate) {
            population[i].vaccinated = 1;
        }
    }
}
