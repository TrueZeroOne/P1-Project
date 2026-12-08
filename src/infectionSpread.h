#ifndef INFECTION_SPREAD_H
#define INFECTION_SPREAD_H

void formatNumber(long n, char* out);

infectionCounts countPopulation(const person* population, settings settings);

void seedInfection(person* population, settings settings);
infectionCounts stepInfection(person* population, settings settings);

void runSimulation(person* population, settings settings);

#endif


