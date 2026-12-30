//// h
/*
 * A team must not contain a younger player with a higher score than an older one. Returns the largest total score of a team
 * chosen from the n players.
 */
int best_team_score(const int *scores, const int *ages, int n);
//// v1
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
//// v2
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
//// test
TEST(examples) {
    CHECK_INT(34, best_team_score((int[]){1, 3, 5, 10, 15}, INTS(1, 2, 3, 4, 5)));
    CHECK_INT(16, best_team_score((int[]){4, 5, 6, 5}, INTS(2, 1, 2, 1)));
    CHECK_INT(6, best_team_score((int[]){1, 2, 3, 5}, INTS(8, 9, 10, 1)));
    CHECK_INT(20, best_team_score((int[]){5, 5, 5, 5}, INTS(3, 1, 2, 1)));
}
