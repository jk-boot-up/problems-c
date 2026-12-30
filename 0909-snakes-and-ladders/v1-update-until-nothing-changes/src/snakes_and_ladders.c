#include "snakes_and_ladders.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int snakes_and_ladders(int n, int board[n][n]) {
    int goal = n * n, unknown = goal + 1;
    int *throws_to = xmalloc((size_t)(goal + 1) * sizeof *throws_to);
    for (int s = 0; s <= goal; s++) throws_to[s] = unknown;
    throws_to[1] = 0;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int square = 1; square < goal; square++) {
            if (throws_to[square] == unknown) continue;
            for (int next = square + 1; next <= imin(square + 6, goal); next++) {
                int row = (next - 1) / n, column = (next - 1) % n;
                int jump = board[n - 1 - row][row % 2 == 0 ? column : n - 1 - column];
                int end = jump > 0 ? jump : next;
                if (throws_to[square] + 1 >= throws_to[end]) continue;
                throws_to[end] = throws_to[square] + 1;
                changed = true;
            }
        }
    }
    int result = throws_to[goal] == unknown ? -1 : throws_to[goal];
    free(throws_to);
    return result;
}
