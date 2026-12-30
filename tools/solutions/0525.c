//// h
/* nums holds only 0 and 1. Returns the length of the longest contiguous part with as many zeros as ones. */
int find_max_length(const int *nums, int n);
//// v1
int find_max_length(const int *nums, int n) {
    int best = 0;
    for (int start = 0; start < n; start++) {
        int balance = 0;
        for (int end = start; end < n; end++) {
            balance += nums[end] == 1 ? 1 : -1;
            if (balance == 0) best = imax(best, end - start + 1);
        }
    }
    return best;
}
//// v2
int find_max_length(const int *nums, int n) {
    int *first = xmalloc((size_t)(2 * n + 1) * sizeof *first); /* where each balance occurred first; n stands for 0 */
    for (int i = 0; i <= 2 * n; i++) first[i] = -2;           /* not yet */
    first[n] = -1;
    int balance = n, best = 0;
    for (int i = 0; i < n; i++) {
        balance += nums[i] == 1 ? 1 : -1;
        if (first[balance] == -2) first[balance] = i;
        else best = imax(best, i - first[balance]);
    }
    free(first);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_max_length(INTS(0, 1)));
    CHECK_INT(2, find_max_length(INTS(0, 1, 0)));
    CHECK_INT(6, find_max_length(INTS(0, 1, 1, 1, 1, 1, 0, 0, 0)));
    CHECK_INT(6, find_max_length(INTS(0, 0, 1, 0, 0, 0, 1, 1)));
    CHECK_INT(0, find_max_length(INTS(1, 1, 1)));
}
