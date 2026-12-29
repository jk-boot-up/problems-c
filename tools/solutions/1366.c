//// h
/*
 * Each vote lists all teams (letters A to Z), the best first. The team with the most first places leads; ties are decided by
 * the second places and so on, finally by the letter. Returns the ranking; the caller frees it.
 */
char *rank_teams(char *const *votes, int count);
//// v1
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
//// v2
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
//// sub
without a complicated comparator. => without a complicated comparison function.
A comparator goes through the places => A comparison function goes through the places
**O(v · n + n² log n)** — one sort for each of the `n` places => **O(v · n + n³)** — one insertion sort for each of the `n` places
//// test
TEST(examples) {
    CHECK_STR_FREE("ACB", rank_teams(STRS("ABC", "ACB", "ABC", "ACB", "ACB")));
    CHECK_STR_FREE("XWYZ", rank_teams(STRS("WXYZ", "XYZW")));
    CHECK_STR_FREE("ZMNAGUEDSJYLBOPHRQICWFXTVK", rank_teams(STRS("ZMNAGUEDSJYLBOPHRQICWFXTVK")));
    CHECK_STR_FREE("ABC", rank_teams(STRS("BCA", "CAB", "CBA", "ABC", "ACB", "BAC")));
}
