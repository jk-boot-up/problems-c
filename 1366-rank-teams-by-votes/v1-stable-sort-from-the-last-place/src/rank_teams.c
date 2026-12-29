#include "rank_teams.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

char *rank_teams(char *const *votes, int count) {
    int voted[26][26] = {{0}}, n = (int)strlen(votes[0]); /* voted[t][p]: votes that put team t in place p */
    for (int v = 0; v < count; v++) {
        for (int p = 0; p < n; p++) voted[votes[v][p] - 'A'][p]++;
    }
    char *teams = copy_str(votes[0]);
    qsort(teams, (size_t)n, 1, cmp_char);
    for (int p = n - 1; p >= 0; p--) { /* insertion sort, since qsort need not be stable */
        for (int i = 1; i < n; i++) {
            char team = teams[i];
            int j = i;
            for (; j > 0 && voted[teams[j - 1] - 'A'][p] < voted[team - 'A'][p]; j--) teams[j] = teams[j - 1];
            teams[j] = team;
        }
    }
    return teams;
}
