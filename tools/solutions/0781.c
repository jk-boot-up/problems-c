//// h
/*
 * Some rabbits of a forest told how many others have the same color. Returns the smallest possible number of rabbits in the
 * forest.
 */
int num_rabbits(const int *answers, int n);
//// v1
int num_rabbits(const int *answers, int n) {
    int *sorted = copy_ints(answers, n), rabbits = 0;
    sort_ints(sorted, n);
    for (int i = 0; i < n;) {
        int others = sorted[i], end = i + others + 1; /* a color has room for others + 1 equal answers */
        rabbits += others + 1;
        while (i < n && i < end && sorted[i] == others) i++;
    }
    free(sorted);
    return rabbits;
}
//// v2
int num_rabbits(const int *answers, int n) {
    HashMap places = {0}; /* answer -> rabbits that still fit into the last group */
    int rabbits = 0;
    for (int i = 0; i < n; i++) {
        long long *left = map_at(&places, answers[i]);
        if (*left == 0) { /* a new group */
            rabbits += answers[i] + 1;
            *left = answers[i];
        } else {
            --*left;
        }
    }
    map_free(&places);
    return rabbits;
}
//// test
TEST(examples) {
    CHECK_INT(5, num_rabbits(INTS(1, 1, 2)));
    CHECK_INT(11, num_rabbits(INTS(10, 10, 10)));
    CHECK_INT(5, num_rabbits(INTS(1, 0, 1, 0, 0)));
    CHECK_INT(11, num_rabbits(INTS(2, 2, 2, 2, 2, 2, 2, 1, 1)));
}
