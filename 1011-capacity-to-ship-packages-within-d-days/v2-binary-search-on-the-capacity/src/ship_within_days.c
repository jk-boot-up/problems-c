#include "ship_within_days.h"

#include "util.h"

static int days_needed(const int *weights, int n, int capacity) {
    int days = 1, load = 0;
    for (int i = 0; i < n; i++) {
        if (load + weights[i] > capacity) {
            days++;
            load = 0;
        }
        load += weights[i];
    }
    return days;
}

int ship_within_days(const int *weights, int n, int days) {
    int lo = 0, hi = 0;
    for (int i = 0; i < n; i++) {
        lo = imax(lo, weights[i]);
        hi += weights[i];
    }
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (days_needed(weights, n, mid) <= days) hi = mid; else lo = mid + 1;
    }
    return lo;
}
