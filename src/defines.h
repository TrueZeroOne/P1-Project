#ifndef DEFINES_H
#define DEFINES_H

#define RAND32_MAX 0xFFFFFFFF

#define BLUE "\x1b[94m"
#define RED "\x1b[31m"
#define GREEN "\x1b[92m"
#define YELLOW "\x1b[33m"
#define RESET "\x1b[0m"

void seedRand32(uint32_t seed);
uint32_t rand32(void);

static double randomUniform(void) {
    return rand32() / ((double)RAND32_MAX + 1.0); //Returns a random double in [0, 1)
}

typedef enum {
    susceptible, infected, recovered
} infectionState;

typedef struct {
    unsigned int amountOfPeople; // The amount of people that the simulation is run on
    unsigned int contactsPerPerson; // Average daily contacts a person has, where infection spread is possible
    double beta; // The transmission rate of the disease
    double gamma; // Recovery rate, i.e percent change of recovering each day
    unsigned int steps; // Days that the simulation runs
    unsigned int initialInfected;
    unsigned int lowerBound; // Lowest amount of days person can be recovered
    unsigned int upperBound; // Highest amount of days person can be recovered
    // Preventative measures effectiveness
    double vaccinationRate; // Percent chance that a person is vaccinated
    double vaccineEffectiveness; // How much a vaccine lowers the transmission rate (in percent)
    double handwashingEffectiveness; // How much handwashing lowers transmission rate (in percent)
    double maskEffectiveness;
    
    unsigned int usePreventativeMeasures;
} settings;

typedef struct {
    infectionState status;
    int immunityLeft; // Time steps of immunity remaining (only for recovering)
    int* contacts; // Array of contact
    int vaccinated;
} person;

#endif
