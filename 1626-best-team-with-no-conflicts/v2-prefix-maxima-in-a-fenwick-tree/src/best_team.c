#include "best_team.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static int cmp_player(const void *a, const void *b) {
    int age = cmp_int(a, b);
    return age != 0 ? age : cmp_int((const int *)a + 1, (const int *)b + 1);
}

/* Returns how many of the sorted numbers are at most x. */
static int rank_of(const int *sorted, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (sorted[mid] <= x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int best_team_score(const int *scores, const int *ages, int n) {
    int (*players)[2] = xmalloc((size_t)n * sizeof *players), *sorted = copy_ints(scores, n);
    int *tree = xcalloc((size_t)n + 1, sizeof *tree), best = 0; /* largest teams by the rank of their highest score */
    for (int i = 0; i < n; i++) {
        players[i][0] = ages[i];
        players[i][1] = scores[i];
    }
    qsort(players, (size_t)n, sizeof *players, cmp_player);
    sort_ints(sorted, n);
    for (int p = 0; p < n; p++) {
        int score = players[p][1], rank = rank_of(sorted, n, score), team = 0;
        for (int i = rank; i > 0; i &= i - 1) team = imax(team, tree[i]);
        team += score;
        for (int i = rank; i <= n; i += i & -i) tree[i] = imax(tree[i], team);
        best = imax(best, team);
    }
    free(players);
    free(sorted);
    free(tree);
    return best;
}
