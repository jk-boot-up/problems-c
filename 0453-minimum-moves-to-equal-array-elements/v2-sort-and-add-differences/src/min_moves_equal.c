#include "min_moves_equal.h"

#include <stdlib.h>

#include "util.h"

int min_moves(const int *nums, int n) {
    int *a = copy_ints(nums, n), moves = 0;
    sort_ints(a, n);
    for (int i = n - 1; i > 0; i--) moves += a[i] - a[0];
    free(a);
    return moves;
}
