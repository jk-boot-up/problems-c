#include "people_aware_of_secret.h"

#include <stdlib.h>

#include "alloc.h"

int people_aware_of_secret(int n, int delay, int forget) {
    const int mod = 1000000007;
    int *fresh = xcalloc((size_t)n + 1, sizeof *fresh); /* people who learn it on each day */
    long long sharing = 0, know = 0;
    fresh[1] = 1;
    for (int day = 2; day <= n; day++) {
        if (day > delay) sharing += fresh[day - delay];
        if (day > forget) sharing += mod - fresh[day - forget];
        sharing %= mod;
        fresh[day] = (int)sharing;
    }
    for (int day = n - forget + 1; day <= n; day++) know += fresh[day];
    free(fresh);
    return (int)(know % mod);
}
