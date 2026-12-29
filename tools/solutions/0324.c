//// h
/* Rearranges the n numbers (0 to 5000) so that nums[0] < nums[1] > nums[2] < nums[3] ... This is always possible. */
void wiggle_sort(int *nums, int n);
//// v1
void wiggle_sort(int *nums, int n) {
    int *sorted = copy_ints(nums, n), low = (n - 1) / 2, high = n - 1; /* the largest of both halves */
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) nums[i] = i % 2 == 0 ? sorted[low--] : sorted[high--];
    free(sorted);
}
//// v2
void wiggle_sort(int *nums, int n) {
    int count[5001] = {0}, value = 5000;
    for (int i = 0; i < n; i++) count[nums[i]]++;
    for (int start = 1; start >= 0; start--) { /* first the odd places, then the even ones */
        for (int i = start; i < n; i += 2) {
            while (count[value] == 0) value--;
            nums[i] = value;
            count[value]--;
        }
    }
}
//// test
static void check(const int *nums, int n) {
    int *out = copy_ints(nums, n), *sorted = copy_ints(nums, n);
    wiggle_sort(out, n);
    for (int i = 1; i < n; i++) CHECK(i % 2 == 1 ? out[i - 1] < out[i] : out[i - 1] > out[i]);
    sort_ints(out, n);
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) CHECK_INT(sorted[i], out[i]);
    free(out);
    free(sorted);
}

TEST(examples) {
    check(INTS(1, 5, 1, 1, 6, 4));
    check(INTS(1, 3, 2, 2, 3, 1));
    check(INTS(4, 5, 5, 6));
    check(INTS(1));
    check(INTS(1, 1, 2, 1, 2, 2, 1));
}
