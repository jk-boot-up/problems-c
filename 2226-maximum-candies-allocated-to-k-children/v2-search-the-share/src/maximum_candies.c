#include "maximum_candies.h"

#include "util.h"

int maximum_candies(const int *candies, int n, long long k) {
    int lo = 0, hi = 0;
    for (int i = 0; i < n; i++) hi = imax(hi, candies[i]);
    while (lo < hi) {
        int share = lo + (hi - lo + 1) / 2;
        long long children = 0;
        for (int i = 0; i < n; i++) children += candies[i] / share;
        if (children >= k) lo = share; else hi = share - 1;
    }
    return lo;
}
