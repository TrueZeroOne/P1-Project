#ifndef DEFINES_H
#define DEFINES_H

#define RAND32_MAX 0xFFFFFFFF

#define BOLD "\033[1m"
#define BLUE "\033[38;2;80;160;255m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"

void seedRand32(uint32_t seed);
uint32_t rand32(void);

typedef enum {
    susceptible, infected, recovered
} infection_state;

typedef struct {
    unsigned int amountOfPeople; // The amount of people that the simulation is run on
    unsigned int contactsPerPerson; // Average daily contacts a person has, where infection spread is possible
    double beta; // The transmission rate of the disease
    double gamma; // Recovery rate, i.e percent change of recovering each day
    unsigned int steps;; // Days that the simulation runs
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
    int infected;
    int susceptible;
    int recovered;
} infectionCounts;

typedef struct {
    infection_state status;
    int immunityLeft; // Time steps of immunity remaining (only for recovering)
    int* contacts; // Array of contact
    int vaccinated;
} person;

#endif
