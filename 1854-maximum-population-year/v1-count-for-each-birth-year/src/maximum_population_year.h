#ifndef MAXIMUM_POPULATION_YEAR_H
#define MAXIMUM_POPULATION_YEAR_H

/*
 * Each of the n logs is {birth, death}, years from 1950 to 2050; in the year of death, a person does not count. Returns the
 * earliest year with the most living people.
 */
int maximum_population(int (*logs)[2], int n);

#endif
