//// h
/* Returns whether nums is a sorted array that was rotated by any number of places, also by 0. */
bool check(const int *nums, int n);
//// v1
bool check(const int *nums, int n) {
    for (int start = 0; start < n; start++) {
        int i = 1;
        while (i < n && nums[(start + i - 1) % n] <= nums[(start + i) % n]) i++;
        if (i == n) return true;
    }
    return false;
}
//// v2
bool check(const int *nums, int n) {
    int drops = 0;
    for (int i = 0; i < n; i++) drops += nums[i] > nums[(i + 1) % n];
    return drops <= 1;
}
//// test
TEST(examples) {
    CHECK(check(INTS(3, 4, 5, 1, 2)));
    CHECK(!check(INTS(2, 1, 3, 4)));
    CHECK(check(INTS(1, 2, 3)));
    CHECK(check(INTS(1, 1, 1)));
    CHECK(!check(INTS(1, 3, 2, 4)));
}
