#include "stone_game_nine.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

typedef enum { UNKNOWN, ALICE, BOB } Winner;

/* left: stones by their remainder; memo has the size of the first call for each of them. */
static bool alice_wins(int a, int b, int c, Winner memo[a][b][c], int left[3], int sum, bool alice_moves) {
    if (left[0] + left[1] + left[2] == 0) return false;
    Winner *known = &memo[left[0]][left[1]][left[2]];
    if (*known != UNKNOWN) return *known == ALICE;
    bool alice = !alice_moves; /* without a good move, the other player wins */
    for (int kind = 0; kind < 3; kind++) {
        if (left[kind] == 0 || (sum + kind) % 3 == 0) continue;
        left[kind]--;
        if (alice_wins(a, b, c, memo, left, (sum + kind) % 3, !alice_moves) == alice_moves) alice = alice_moves;
        left[kind]++;
    }
    *known = alice ? ALICE : BOB;
    return alice;
}

bool stone_game_ix(const int *stones, int n) {
    int left[3] = {0};
    for (int i = 0; i < n; i++) left[stones[i] % 3]++;
    int a = left[0] + 1, b = left[1] + 1, c = left[2] + 1;
    Winner (*memo)[b][c] = xcalloc((size_t)a, sizeof *memo);
    bool result = alice_wins(a, b, c, memo, left, 0, true);
    free(memo);
    return result;
}
