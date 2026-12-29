#include "zuma_game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"

enum { SIZE = 32, NEVER = 100 };

static void collapse(char *s) {
    for (int i = 0, j; s[i]; i = j) {
        for (j = i; s[j] == s[i];) j++;
        if (j - i < 3) continue;
        memmove(s + i, s + j, strlen(s + j) + 1);
        j = 0; /* start again */
    }
}

/* Returns the fewest further balls, or NEVER. */
static int solve(StrMap *memo, const char *board, const char *hand) {
    if (!*board) return 0;
    if (!*hand) return NEVER;
    char key[SIZE];
    snprintf(key, SIZE, "%s %s", board, hand);
    long long *known = smap_find(memo, key);
    if (known) return (int)*known;
    int best = NEVER;
    for (int k = 0; hand[k]; k++) {
        if (k > 0 && hand[k] == hand[k - 1]) continue;
        char next[SIZE], rest[SIZE];
        snprintf(rest, SIZE, "%.*s%s", k, hand, hand + k + 1);
        for (int i = 0; i <= (int)strlen(board); i++) {
            snprintf(next, SIZE, "%.*s%c%s", i, board, hand[k], board + i);
            collapse(next);
            best = imin(best, 1 + solve(memo, next, rest));
        }
    }
    smap_put(memo, key, best);
    return best;
}

int find_min_step(const char *board, const char *hand) {
    char *sorted = copy_str(hand);
    qsort(sorted, strlen(sorted), 1, cmp_char);
    StrMap memo = {0};
    int best = solve(&memo, board, sorted);
    smap_free(&memo);
    free(sorted);
    return best >= NEVER ? -1 : best;
}
