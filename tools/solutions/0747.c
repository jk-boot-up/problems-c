//// h
/* Returns the index of the largest number if it is at least twice as large as every other one, else -1. */
int dominant_index(const int *nums, int n);
//// v1
int dominant_index(const int *nums, int n) {
    for (int i = 0; i < n; i++) {
        int j = 0;
        while (j < n && (j == i || nums[i] >= 2 * nums[j])) j++;
        if (j == n) return i;
    }
    return -1;
}
//// v2
int dominant_index(const int *nums, int n) {
    int best = -1, second = -1, index = -1;
    for (int i = 0; i < n; i++) {
        if (nums[i] > best) {
            second = best;
            best = nums[i];
            index = i;
        } else if (nums[i] > second) {
            second = nums[i];
        }
    }
    return best >= 2 * second ? index : -1;
}
//// test
TEST(examples) {
    CHECK_INT(1, dominant_index(INTS(3, 6, 1, 0)));
    CHECK_INT(-1, dominant_index(INTS(1, 2, 3, 4)));
    CHECK_INT(0, dominant_index(INTS(1, 0)));
}
