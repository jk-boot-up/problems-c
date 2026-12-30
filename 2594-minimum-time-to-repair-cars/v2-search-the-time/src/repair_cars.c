#include "repair_cars.h"

#include <math.h>

long long repair_cars(const int *ranks, int n, int cars) {
    long long lo = 1, hi = (long long)ranks[0] * cars * cars;
    while (lo < hi) {
        long long time = lo + (hi - lo) / 2, repaired = 0;
        for (int i = 0; i < n; i++) repaired += (long long)sqrt((double)(time / ranks[i]));
        if (repaired >= cars) hi = time; else lo = time + 1;
    }
    return lo;
}
