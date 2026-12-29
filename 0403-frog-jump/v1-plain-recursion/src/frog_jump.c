#include "frog_jump.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

/* Continues from stone i after a jump of length k. */
static bool cross(const int *stones, int n, int i, int k) {
    if (i == n - 1) return true;
    for (int next = imax(1, k - 1); next <= k + 1; next++) {
        int target = stones[i] + next;
        const int *stone = bsearch(&target, stones + i + 1, (size_t)(n - i - 1), sizeof *stones, cmp_int);
        if (stone && cross(stones, n, (int)(stone - stones), next)) return true;
    }
    return false;
}

bool can_cross(const int *stones, int n) {
    return cross(stones, n, 0, 0);
}
