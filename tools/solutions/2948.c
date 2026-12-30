//// h
/*
 * Two numbers may be swapped if they differ by at most limit, any number of times. Writes the lexicographically smallest
 * array that can be reached to out.
 */
void lexicographically_smallest_array(const int *nums, int n, int limit, int *out);
//// v1
void lexicographically_smallest_array(const int *nums, int n, int limit, int *out) {
    memcpy(out, nums, (size_t)n * sizeof *out);
    for (bool changed = true; changed;) {
        changed = false;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (out[i] <= out[j] || out[i] - out[j] > limit) continue;
                swap_int(&out[i], &out[j]);
                changed = true;
            }
        }
    }
}
//// v2
void lexicographically_smallest_array(const int *nums, int n, int limit, int *out) {
    int (*by_value)[2] = xmalloc((size_t)n * sizeof *by_value); /* {value, index} */
    int *places = xmalloc((size_t)n * sizeof *places);
    for (int i = 0; i < n; i++) {
        by_value[i][0] = nums[i];
        by_value[i][1] = i;
    }
    qsort(by_value, (size_t)n, sizeof *by_value, cmp_first);
    for (int i = 0; i < n; i++) places[i] = by_value[i][1];
    for (int from = 0, to; from < n; from = to) {
        to = from + 1;
        while (to < n && by_value[to][0] - by_value[to - 1][0] <= limit) to++;
        sort_ints(places + from, to - from);
        for (int k = from; k < to; k++) out[places[k]] = by_value[k][0];
    }
    free(by_value);
    free(places);
}
//// test
TEST(examples) {
    int out[6];
    lexicographically_smallest_array(INTS(1, 5, 3, 9, 8), 2, out);
    CHECK_ARR(out, 5, 1, 3, 5, 8, 9);
    lexicographically_smallest_array(INTS(1, 7, 6, 18, 2, 1), 3, out);
    CHECK_ARR(out, 6, 1, 6, 7, 18, 1, 2);
    lexicographically_smallest_array(INTS(1, 7, 28, 19, 10), 3, out);
    CHECK_ARR(out, 5, 1, 7, 28, 19, 10);
    lexicographically_smallest_array(INTS(5), 1, out);
    CHECK_ARR(out, 1, 5);
}
