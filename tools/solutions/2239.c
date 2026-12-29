//// h
/* Returns the number that is closest to 0; of two equally close ones the larger one. */
int find_closest_number(const int *nums, int n);
//// v1
static int by_distance(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return abs(x) != abs(y) ? abs(x) - abs(y) : (x < y) - (x > y);
}

int find_closest_number(const int *nums, int n) {
    int *sorted = copy_ints(nums, n);
    qsort(sorted, (size_t)n, sizeof *sorted, by_distance);
    int closest = sorted[0];
    free(sorted);
    return closest;
}
//// v2
int find_closest_number(const int *nums, int n) {
    int best = nums[0];
    for (int i = 1; i < n; i++) {
        int a = abs(nums[i]), b = abs(best);
        if (a < b || (a == b && nums[i] > best)) best = nums[i];
    }
    return best;
}
//// sub
**Comparator.** => **Comparison function.**
the boxed numbers. => the sorted copy.
//// test
TEST(examples) {
    CHECK_INT(1, find_closest_number(INTS(-4, -2, 1, 4, 8)));
    CHECK_INT(1, find_closest_number(INTS(2, -1, 1)));
    CHECK_INT(-3, find_closest_number(INTS(-3, 5, -7)));
}
