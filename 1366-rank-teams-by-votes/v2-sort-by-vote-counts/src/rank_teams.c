#include "rank_teams.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

typedef struct {
    int voted[26]; /* votes per place */
    char name;
} Team;

static int by_rank(const void *a, const void *b) {
    const Team *x = a, *y = b;
    for (int p = 0; p < 26; p++) {
        if (x->voted[p] != y->voted[p]) return y->voted[p] - x->voted[p];
    }
    return x->name - y->name;
}

char *rank_teams(char *const *votes, int count) {
    Team teams[26] = {{{0}, 0}};
    for (int v = 0; v < count; v++) {
        for (int p = 0; votes[v][p]; p++) {
            Team *team = &teams[votes[v][p] - 'A'];
            team->voted[p]++;
            team->name = votes[v][p];
        }
    }
    qsort(teams, 26, sizeof *teams, by_rank); /* letters without votes come last */
    int n = (int)strlen(votes[0]);
    char *ranking = copy_mem(votes[0], n);
    for (int i = 0; i < n; i++) ranking[i] = teams[i].name;
    return ranking;
}
