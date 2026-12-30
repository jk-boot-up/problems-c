#include "divisor_game.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

bool divisor_game(int n) {
    bool *wins = xcalloc((size_t)n + 1, sizeof *wins);
    for (int m = 2; m <= n; m++) {
        for (int x = 1; x < m && !wins[m]; x++) wins[m] = m % x == 0 && !wins[m - x];
    }
    bool result = wins[n];
    free(wins);
    return result;
}
