//// h
/*
 * Removes a third of the numbers (count is a multiple of 3). Returns the smallest possible value of the sum of the first
 * half of the rest minus the sum of its second half.
 */
long long minimum_difference(const int *nums, int count);
//// v1
long long minimum_difference(const int *nums, int count) {
    int n = count / 3;
    long long best = LLONG_MAX;
    for (int border = n; border <= 2 * n; border++) {
        int *sorted = copy_ints(nums, count); /* each side for itself */
        sort_ints(sorted, border);
        sort_ints(sorted + border, count - border);
        long long difference = 0;
        for (int i = 0; i < n; i++) difference += sorted[i] - sorted[count - 1 - i];
        best = lmin(best, difference);
        free(sorted);
    }
    return best;
}
//// v2
long long minimum_difference(const int *nums, int count) {
    int n = count / 3;
    long long *left = xmalloc(((size_t)n + 1) * sizeof *left); /* sum of the smallest n of the first n + i numbers */
    long long sum = 0, best = LLONG_MAX;
    Heap chosen = {0}; /* the largest on top */
    for (int i = 0; i < 2 * n; i++) {
        heap_push(&chosen, -nums[i], 0, 0);
        sum += nums[i];
        if (i >= n) sum += heap_pop(&chosen).key;
        if (i >= n - 1) left[i - n + 1] = sum;
    }
    chosen.len = 0; /* now the smallest on top */
    sum = 0;
    for (int i = 3 * n - 1; i >= n; i--) {
        heap_push(&chosen, nums[i], 0, 0);
        sum += nums[i];
        if (i < 2 * n) sum -= heap_pop(&chosen).key;
        if (i <= 2 * n) best = lmin(best, left[i - n] - sum);
    }
    free(left);
    heap_free(&chosen);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(-1, minimum_difference(INTS(3, 1, 2)));
    CHECK_INT(1, minimum_difference(INTS(7, 9, 5, 8, 1, 3)));
    CHECK_INT(-18, minimum_difference(INTS(1, 2, 3, 4, 5, 6, 7, 8, 9)));
}
