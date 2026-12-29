//// h
/* nums holds n values from 1 to n - 1, and only one value is repeated. Returns that value. */
int find_duplicate(const int *nums, int n);
//// v1
int find_duplicate(const int *nums, int n) {
    HashMap seen = {0};
    int duplicate = -1;
    for (int i = 0; i < n && duplicate < 0; i++) {
        if (!map_add(&seen, nums[i])) duplicate = nums[i];
    }
    map_free(&seen);
    return duplicate;
}
//// v2
int find_duplicate(const int *nums, int n) {
    (void)n; /* the values themselves keep us inside the array */
    int slow = nums[0], fast = nums[nums[0]];
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[nums[fast]];
    }
    slow = 0;
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[fast];
    }
    return slow;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_duplicate(INTS(1, 3, 4, 2, 2)));
    CHECK_INT(3, find_duplicate(INTS(3, 1, 3, 4, 2)));
    CHECK_INT(3, find_duplicate(INTS(3, 3, 3, 3, 3)));
}
