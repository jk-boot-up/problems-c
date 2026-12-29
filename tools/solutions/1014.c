//// h
/* Returns the largest values[i] + values[j] + i - j with i < j. */
int max_score_sightseeing_pair(const int *values, int n);
//// v1
int max_score_sightseeing_pair(const int *values, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) best = imax(best, values[i] + values[j] + i - j);
    }
    return best;
}
//// v2
int max_score_sightseeing_pair(const int *values, int n) {
    int left = values[0], best = 0; /* left: largest values[i] + i so far */
    for (int j = 1; j < n; j++) {
        best = imax(best, left + values[j] - j);
        left = imax(left, values[j] + j);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(11, max_score_sightseeing_pair(INTS(8, 1, 5, 2, 6)));
    CHECK_INT(2, max_score_sightseeing_pair(INTS(1, 2)));
    CHECK_INT(13, max_score_sightseeing_pair(INTS(1, 3, 5, 9, 5)));
}
