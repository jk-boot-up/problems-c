#include "max_running_time.h"

#include "util.h"

long long max_run_time(int n, const int *batteries, int count) {
    long long lo = 0, hi = 0;
    for (int i = 0; i < count; i++) hi += batteries[i];
    hi /= n;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2, usable = 0;
        for (int i = 0; i < count; i++) usable += lmin(batteries[i], mid);
        if (usable >= n * mid) lo = mid; else hi = mid - 1;
    }
    return lo;
}
