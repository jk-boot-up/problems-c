#include "number_game.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

static int remove_smallest(int *left, int n) {
    int best = 0;
    for (int i = 1; i < n; i++) {
        if (left[i] < left[best]) best = i;
    }
    int value = left[best];
    left[best] = INT_MAX;
    return value;
}

void number_game(const int *nums, int n, int *out) {
    int *left = copy_ints(nums, n);
    for (int i = 0; i < n; i += 2) {
        out[i + 1] = remove_smallest(left, n);
        out[i] = remove_smallest(left, n);
    }
    free(left);
}
