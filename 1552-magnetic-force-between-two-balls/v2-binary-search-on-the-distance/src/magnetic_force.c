#include "magnetic_force.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

static bool fits(const int *sorted, int n, int m, int distance) {
    int placed = 1, last = sorted[0];
    for (int i = 1; i < n; i++) {
        if (sorted[i] - last < distance) continue;
        placed++;
        last = sorted[i];
    }
    return placed >= m;
}

int max_distance(const int *position, int n, int m) {
    int *sorted = copy_ints(position, n);
    sort_ints(sorted, n);
    int lo = 1, hi = (sorted[n - 1] - sorted[0]) / (m - 1);
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (fits(sorted, n, m, mid)) lo = mid; else hi = mid - 1;
    }
    free(sorted);
    return lo;
}
