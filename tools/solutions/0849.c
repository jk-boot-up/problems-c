//// h
/* 1 is a taken seat, 0 a free one; there is at least one of each. Returns the largest distance of a free seat to its next person. */
int max_dist_to_closest(const int *seats, int n);
//// v1
int max_dist_to_closest(const int *seats, int n) {
    int *left = xmalloc((size_t)n * sizeof *left), right = n, best = 0; /* distance to the next person on each side */
    for (int i = 0; i < n; i++) left[i] = seats[i] == 1 ? 0 : i == 0 ? n : left[i - 1] + 1;
    for (int i = n - 1; i >= 0; i--) {
        right = seats[i] == 1 ? 0 : right + 1;
        best = imax(best, imin(left[i], right));
    }
    free(left);
    return best;
}
//// v2
int max_dist_to_closest(const int *seats, int n) {
    int last = -1, best = 0;
    for (int i = 0; i < n; i++) {
        if (seats[i] == 0) continue;
        best = last < 0 ? i : imax(best, (i - last) / 2);
        last = i;
    }
    return imax(best, n - 1 - last);
}
//// test
TEST(examples) {
    CHECK_INT(2, max_dist_to_closest(INTS(1, 0, 0, 0, 1, 0, 1)));
    CHECK_INT(3, max_dist_to_closest(INTS(1, 0, 0, 0)));
    CHECK_INT(1, max_dist_to_closest(INTS(0, 1)));
    CHECK_INT(3, max_dist_to_closest(INTS(0, 0, 0, 1, 0, 0, 1)));
}
