#include "brew_potions.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

long long min_time(const int *skill, int n, const int *mana, int m) {
    long long *done = xcalloc((size_t)n, sizeof *done); /* when each wizard is free */
    for (int j = 0; j < m; j++) {
        long long t = 0;
        for (int i = 0; i < n; i++) t = lmax(t, done[i]) + (long long)skill[i] * mana[j];
        done[n - 1] = t;
        for (int i = n - 2; i >= 0; i--) done[i] = done[i + 1] - (long long)skill[i + 1] * mana[j];
    }
    long long result = done[n - 1];
    free(done);
    return result;
}
