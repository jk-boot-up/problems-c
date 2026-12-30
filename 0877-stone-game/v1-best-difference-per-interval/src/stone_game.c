#include "stone_game.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

bool stone_game(const int *piles, int n) {
    int (*lead)[n] = xmalloc((size_t)n * sizeof *lead); /* lead[i][j]: of the player whose turn it is with piles i to j */
    for (int i = n - 1; i >= 0; i--) {
        lead[i][i] = piles[i];
        for (int j = i + 1; j < n; j++) lead[i][j] = imax(piles[i] - lead[i + 1][j], piles[j] - lead[i][j - 1]);
    }
    bool wins = lead[0][n - 1] > 0;
    free(lead);
    return wins;
}
