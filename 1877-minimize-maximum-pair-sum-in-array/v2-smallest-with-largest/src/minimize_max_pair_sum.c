#include "minimize_max_pair_sum.h"

#include <stdlib.h>

#include "util.h"

int min_pair_sum(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), worst = 0;
    sort_ints(sorted, n);
    for (int i = 0, j = n - 1; i < j; i++, j--) worst = imax(worst, sorted[i] + sorted[j]);
    free(sorted);
    return worst;
}
