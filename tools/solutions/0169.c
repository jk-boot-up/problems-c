//// h
/* Returns the value that fills more than half of nums; it is guaranteed to exist. */
int majority_element(const int *nums, int n);
//// v1
int majority_element(const int *nums, int n) {
    HashMap count = {0};
    int majority = nums[0];
    for (int i = 0; i < n; i++) {
        if (++*map_at(&count, nums[i]) > n / 2) {
            majority = nums[i];
            break;
        }
    }
    map_free(&count);
    return majority;
}
//// v2
int majority_element(const int *nums, int n) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    int middle = sorted[n / 2];
    free(sorted);
    return middle;
}
//// v3
int majority_element(const int *nums, int n) {
    int candidate = 0, count = 0;
    for (int i = 0; i < n; i++) {
        if (count == 0) {
            candidate = nums[i];
        }
        count += (nums[i] == candidate) ? 1 : -1;
    }
    return candidate;
}
//// test
TEST(example1) {
    CHECK_INT(3, majority_element(INTS(3, 2, 3)));
}

TEST(example2) {
    CHECK_INT(2, majority_element(INTS(2, 2, 1, 1, 1, 2, 2)));
}

TEST(single) {
    CHECK_INT(-7, majority_element(INTS(-7)));
}
