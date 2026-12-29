#include "cheapest_flights.h"

#include <limits.h>

#include "util.h"

static long long cheapest(int (*flights)[3], int count, int city, int dst, int left) {
    if (city == dst) return 0;
    long long best = INT_MAX;
    if (left == 0) return best;
    for (int i = 0; i < count; i++) {
        const int *f = flights[i];
        if (f[0] == city) best = lmin(best, f[2] + cheapest(flights, count, f[1], dst, left - 1));
    }
    return best;
}

int find_cheapest_price(int n, int (*flights)[3], int count, int src, int dst, int k) {
    (void)n;
    long long price = cheapest(flights, count, src, dst, k + 1);
    return price >= INT_MAX ? -1 : (int)price;
}
