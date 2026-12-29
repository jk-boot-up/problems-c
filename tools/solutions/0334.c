//// h
/* Returns whether three values, in their order in nums, are strictly increasing. */
bool increasing_triplet(const int *nums, int n);
//// v1
bool increasing_triplet(const int *nums, int n) {
    int *least = copy_ints(nums, n), *greatest = copy_ints(nums, n);
    for (int i = 1; i < n; i++) least[i] = imin(least[i - 1], nums[i]);
    for (int i = n - 2; i >= 0; i--) greatest[i] = imax(greatest[i + 1], nums[i]);
    bool found = false;
    for (int i = 0; i < n && !found; i++) found = least[i] < nums[i] && nums[i] < greatest[i];
    free(least);
    free(greatest);
    return found;
}
//// v2
bool increasing_triplet(const int *nums, int n) {
    int first = INT_MAX, second = INT_MAX; /* smallest end of an increasing row of one and of two values */
    for (int i = 0; i < n; i++) {
        if (nums[i] <= first) first = nums[i];
        else if (nums[i] <= second) second = nums[i];
        else return true;
    }
    return false;
}
//// test
TEST(examples) {
    CHECK(increasing_triplet(INTS(1, 2, 3, 4, 5)));
    CHECK(!increasing_triplet(INTS(5, 4, 3, 2, 1)));
    CHECK(increasing_triplet(INTS(2, 1, 5, 0, 4, 6)));
}
