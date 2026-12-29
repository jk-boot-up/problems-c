//// h
/* Moves all even numbers in front of the odd ones; the order within the two parts does not matter. */
void sort_array_by_parity(int *nums, int n);
//// v1
void sort_array_by_parity(int *nums, int n) {
    int *old = copy_ints(nums, n), k = 0;
    for (int parity = 0; parity < 2; parity++) {
        for (int i = 0; i < n; i++) {
            if (old[i] % 2 == parity) nums[k++] = old[i];
        }
    }
    free(old);
}
//// v2
void sort_array_by_parity(int *nums, int n) {
    int even = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] % 2 == 0) swap_int(&nums[i], &nums[even++]);
    }
}
//// test
static void check(const int *nums, int n) {
    int *out = copy_ints(nums, n), *sorted = copy_ints(nums, n);
    sort_array_by_parity(out, n);
    for (int i = 1; i < n; i++) CHECK(out[i - 1] % 2 <= out[i] % 2);
    sort_ints(out, n);
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) CHECK_INT(sorted[i], out[i]);
    free(out);
    free(sorted);
}

TEST(examples) {
    check(INTS(3, 1, 2, 4));
    check(INTS(0));
    check(INTS(1, 3, 5));
    check(INTS(2, 7, 0, 9, 9, 4));
}
