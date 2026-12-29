#include "days_for_bouquets.h"

#include <limits.h>

#include "util.h"

static int bouquets(const int *bloom_day, int n, int day, int k) {
    int made = 0, row = 0;
    for (int i = 0; i < n; i++) {
        row = bloom_day[i] <= day ? row + 1 : 0;
        if (row < k) continue;
        made++;
        row = 0;
    }
    return made;
}

int min_days(const int *bloom_day, int n, int m, int k) {
    if ((long long)m * k > n) return -1;
    int lo = INT_MAX, hi = 0;
    for (int i = 0; i < n; i++) {
        lo = imin(lo, bloom_day[i]);
        hi = imax(hi, bloom_day[i]);
    }
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (bouquets(bloom_day, n, mid, k) >= m) hi = mid; else lo = mid + 1;
    }
    return lo;
}
