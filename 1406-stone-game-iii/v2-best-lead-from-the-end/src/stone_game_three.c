#include "stone_game_three.h"

#include <limits.h>

#include "util.h"

const char *stone_game_iii(const int *stone_value, int n) {
    int lead[4] = {0}; /* lead[j % 4] for the next three positions */
    for (int i = n - 1; i >= 0; i--) {
        int best = INT_MIN, taken = 0;
        for (int j = i; j < imin(i + 3, n); j++) {
            taken += stone_value[j];
            int rest = j + 1 == n ? 0 : lead[(j + 1) % 4];
            best = imax(best, taken - rest);
        }
        lead[i % 4] = best;
    }
    return lead[0] > 0 ? "Alice" : lead[0] < 0 ? "Bob" : "Tie";
}
