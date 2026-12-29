#include "koko_eating_bananas.h"

#include "util.h"

int min_eating_speed(const int *piles, int n, int h) {
    int lo = 1, hi = 1;
    for (int i = 0; i < n; i++) hi = imax(hi, piles[i]);
    while (lo < hi) {
        int k = lo + (hi - lo) / 2;
        long long hours = 0;
        for (int i = 0; i < n; i++) hours += (piles[i] - 1) / k + 1; /* piles[i] / k, rounded up */
        if (hours <= h) hi = k; else lo = k + 1;
    }
    return lo;
}
