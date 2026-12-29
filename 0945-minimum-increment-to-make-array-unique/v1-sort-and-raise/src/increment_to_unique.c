#include "increment_to_unique.h"

#include <stdlib.h>

#include "util.h"

int min_increment_for_unique(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), moves = 0, next = 0; /* next: the smallest free number */
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) {
        next = imax(next, sorted[i]);
        moves += next - sorted[i];
        next++;
    }
    free(sorted);
    return moves;
}
