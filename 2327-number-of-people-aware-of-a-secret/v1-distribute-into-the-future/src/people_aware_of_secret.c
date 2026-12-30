#include "people_aware_of_secret.h"

#include <stdlib.h>

#include "alloc.h"

int people_aware_of_secret(int n, int delay, int forget) {
    const int mod = 1000000007;
    int *fresh = xcalloc((size_t)n + 1, sizeof *fresh); /* people who learn it on each day */
    long long know = 0;
    fresh[1] = 1;
    for (int day = 1; day <= n; day++) {
        for (int later = day + delay; later < day + forget && later <= n; later++) {
            fresh[later] = (fresh[later] + fresh[day]) % mod;
        }
        if (day + forget > n) know += fresh[day];
    }
    free(fresh);
    return (int)(know % mod);
}
