#include "heaters.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

int find_radius(const int *houses, int m, const int *heaters, int n) {
    int *sorted = copy_ints(heaters, n), radius = 0;
    sort_ints(sorted, n);
    for (int i = 0; i < m; i++) {
        int lo = 0, hi = n; /* search the first heater that is not in front of the house */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (sorted[mid] < houses[i]) lo = mid + 1; else hi = mid;
        }
        int left = lo > 0 ? houses[i] - sorted[lo - 1] : INT_MAX;
        int right = lo < n ? sorted[lo] - houses[i] : INT_MAX;
        radius = imax(radius, imin(left, right));
    }
    free(sorted);
    return radius;
}
