#include "stone_game_three.h"

#include <limits.h>

#include "util.h"

/* Returns the best lead of the player whose turn it is with these n stones. */
static int lead(const int *stones, int n) {
    if (n == 0) return 0;
    int best = INT_MIN, taken = 0;
    for (int k = 1; k <= imin(3, n); k++) {
        taken += stones[k - 1];
        best = imax(best, taken - lead(stones + k, n - k));
    }
    return best;
}

const char *stone_game_iii(const int *stone_value, int n) {
    int alice = lead(stone_value, n);
    return alice > 0 ? "Alice" : alice < 0 ? "Bob" : "Tie";
}
