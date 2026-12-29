#include "maximum_population_year.h"

enum { FIRST = 1950, YEARS = 101 };

int maximum_population(int (*logs)[2], int n) {
    int change[YEARS] = {0}, best = 0, year = 0, alive = 0;
    for (int i = 0; i < n; i++) {
        change[logs[i][0] - FIRST]++;
        change[logs[i][1] - FIRST]--;
    }
    for (int i = 0; i < YEARS; i++) {
        alive += change[i];
        if (alive > best) {
            best = alive;
            year = FIRST + i;
        }
    }
    return year;
}
