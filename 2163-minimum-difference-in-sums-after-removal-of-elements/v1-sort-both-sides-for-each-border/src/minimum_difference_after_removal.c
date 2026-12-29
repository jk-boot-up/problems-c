#include "minimum_difference_after_removal.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

long long minimum_difference(const int *nums, int count) {
    int n = count / 3;
    long long best = LLONG_MAX;
    for (int border = n; border <= 2 * n; border++) {
        int *sorted = copy_ints(nums, count); /* each side for itself */
        sort_ints(sorted, border);
        sort_ints(sorted + border, count - border);
        long long difference = 0;
        for (int i = 0; i < n; i++) difference += sorted[i] - sorted[count - 1 - i];
        best = lmin(best, difference);
        free(sorted);
    }
    return best;
}
