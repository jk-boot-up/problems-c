#include "delete_and_earn.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int delete_and_earn(const int *nums, int n) {
    int max = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    int *points = xcalloc((size_t)max + 1, sizeof *points);
    for (int i = 0; i < n; i++) points[nums[i]] += nums[i];
    int skip = 0, best = 0; /* best without the previous value, best overall */
    for (int x = 0; x <= max; x++) {
        int take = skip + points[x];
        skip = best;
        best = imax(best, take);
    }
    free(points);
    return best;
}
