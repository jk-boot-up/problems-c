//// h
/* Returns the largest j - i with i < j and nums[i] <= nums[j], or 0. */
int max_width_ramp(const int *nums, int n);
//// v1
int max_width_ramp(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = n - 1; j - i > best; j--) {
            if (nums[i] <= nums[j]) best = j - i;
        }
    }
    return best;
}
//// v2
static int by_value_and_index(const void *a, const void *b) {
    const int *p = a, *q = b;
    return p[0] != q[0] ? cmp_int(p, q) : cmp_int(p + 1, q + 1);
}

int max_width_ramp(const int *nums, int n) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order), best = 0, first = n; /* {value, index} */
    for (int i = 0; i < n; i++) {
        order[i][0] = nums[i];
        order[i][1] = i;
    }
    qsort(order, (size_t)n, sizeof *order, by_value_and_index);
    for (int k = 0; k < n; k++) {
        best = imax(best, order[k][1] - first);
        first = imin(first, order[k][1]);
    }
    free(order);
    return best;
}
//// v3
int max_width_ramp(const int *nums, int n) {
    Vec starts = {0};
    for (int i = 0; i < n; i++) {
        if (starts.len == 0 || nums[i] < nums[vec_top(&starts)]) vec_push(&starts, i);
    }
    int best = 0;
    for (int j = n - 1; j > best; j--) {
        while (starts.len > 0 && nums[vec_top(&starts)] <= nums[j]) best = imax(best, j - vec_pop(&starts));
    }
    vec_free(&starts);
    return best;
}
//// sub
After a stable sort by value, => After sorting by value, and by index for equal values,
//// test
TEST(examples) {
    CHECK_INT(4, max_width_ramp(INTS(6, 0, 8, 2, 1, 5)));
    CHECK_INT(7, max_width_ramp(INTS(9, 8, 1, 0, 1, 9, 4, 0, 4, 1)));
    CHECK_INT(0, max_width_ramp(INTS(3, 2, 1)));
    CHECK_INT(1, max_width_ramp(INTS(2, 2)));
}
