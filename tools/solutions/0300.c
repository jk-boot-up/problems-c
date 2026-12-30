//// h
/* Returns the length of the longest strictly increasing subsequence. */
int length_of_lis(const int *nums, int n);
//// v1
int length_of_lis(const int *nums, int n) {
    int best = 0;
    int *len = xmalloc((size_t)n * sizeof *len); /* len[i] = longest one that ends at i */
    for (int i = 0; i < n; i++) {
        len[i] = 1;
        for (int j = 0; j < i; j++) {
            if (nums[j] < nums[i]) len[i] = imax(len[i], len[j] + 1);
        }
        best = imax(best, len[i]);
    }
    free(len);
    return best;
}
//// v2
int length_of_lis(const int *nums, int n) {
    int *tails = xmalloc((size_t)n * sizeof *tails); /* tails[k] = smallest end of a subsequence of length k + 1 */
    int size = 0;
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = size;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (tails[mid] < nums[i]) lo = mid + 1; else hi = mid;
        }
        tails[lo] = nums[i];
        if (lo == size) size++;
    }
    free(tails);
    return size;
}
//// test
TEST(examples) {
    CHECK_INT(4, length_of_lis(INTS(10, 9, 2, 5, 3, 7, 101, 18)));
    CHECK_INT(4, length_of_lis(INTS(0, 1, 0, 3, 2, 3)));
    CHECK_INT(1, length_of_lis(INTS(7, 7, 7, 7)));
}

TEST(decreasing) {
    CHECK_INT(1, length_of_lis(INTS(5, 4, 3, 2, 1)));
}
