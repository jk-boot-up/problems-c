#include "consecutive_ones.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"
#include "vec.h"

int min_moves(const int *nums, int n, int k) {
    Vec at = {0}; /* indices of the ones */
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        if (nums[i] == 1) vec_push(&at, i);
    }
    for (int i = 0; i + k <= at.len; i++) {
        int mid = i + k / 2, cost = 0;
        for (int j = i; j < i + k; j++) cost += abs(at.data[j] - at.data[mid]) - abs(j - mid);
        best = imin(best, cost);
    }
    vec_free(&at);
    return best;
}
