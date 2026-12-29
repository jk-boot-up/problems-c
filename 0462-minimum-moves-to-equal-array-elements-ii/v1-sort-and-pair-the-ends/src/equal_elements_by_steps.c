#include "equal_elements_by_steps.h"

#include <stdlib.h>

#include "util.h"

int min_moves2(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), moves = 0;
    sort_ints(sorted, n);
    for (int l = 0, r = n - 1; l < r; l++, r--) moves += sorted[r] - sorted[l];
    free(sorted);
    return moves;
}
