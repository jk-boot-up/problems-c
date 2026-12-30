#include "best_team.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static int cmp_player(const void *a, const void *b) {
    int age = cmp_int(a, b);
    return age != 0 ? age : cmp_int((const int *)a + 1, (const int *)b + 1);
}

int best_team_score(const int *scores, const int *ages, int n) {
    int (*players)[2] = xmalloc((size_t)n * sizeof *players), *team = xcalloc((size_t)n, sizeof *team), best = 0;
    for (int i = 0; i < n; i++) {
        players[i][0] = ages[i];
        players[i][1] = scores[i];
    }
    qsort(players, (size_t)n, sizeof *players, cmp_player);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (players[j][1] <= players[i][1]) team[i] = imax(team[i], team[j]);
        }
        team[i] += players[i][1];
        best = imax(best, team[i]);
    }
    free(players);
    free(team);
    return best;
}
