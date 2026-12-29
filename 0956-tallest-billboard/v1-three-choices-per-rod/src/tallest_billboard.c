#include "tallest_billboard.h"

#include "util.h"

/* Uses the next of n rods; rest is their total length. */
static void place(const int *rods, int n, int left, int right, int rest, int *best) {
    if (left == right) *best = imax(*best, left);
    if (n == 0 || left + right + rest <= 2 * *best) return;
    rest -= rods[0];
    place(rods + 1, n - 1, left + rods[0], right, rest, best);
    place(rods + 1, n - 1, left, right + rods[0], rest, best);
    place(rods + 1, n - 1, left, right, rest, best);
}

int tallest_billboard(const int *rods, int n) {
    int total = 0, best = 0;
    for (int i = 0; i < n; i++) total += rods[i];
    place(rods, n, 0, 0, total, &best);
    return best;
}
