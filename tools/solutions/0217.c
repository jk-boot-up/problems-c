//// h
/* Returns whether some value occurs more than once. */
bool contains_duplicate(const int *nums, int n);
//// v1
bool contains_duplicate(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    bool found = false;
    for (int i = 1; i < n && !found; i++) found = a[i] == a[i - 1];
    free(a);
    return found;
}
//// v2
bool contains_duplicate(const int *nums, int n) {
    HashMap seen = {0};
    bool found = false;
    for (int i = 0; i < n && !found; i++) found = !map_add(&seen, nums[i]);
    map_free(&seen);
    return found;
}
//// test
TEST(examples) {
    CHECK(contains_duplicate(INTS(1, 2, 3, 1)));
    CHECK(!contains_duplicate(INTS(1, 2, 3, 4)));
    CHECK(contains_duplicate(INTS(1, 1, 1, 3, 3, 4, 3, 2, 4, 2)));
}

TEST(single) {
    CHECK(!contains_duplicate(INTS(7)));
}
