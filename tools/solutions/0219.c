//// h
/* Returns whether two equal values are at most k places apart. */
bool contains_nearby_duplicate(const int *nums, int n, int k);
//// v1
bool contains_nearby_duplicate(const int *nums, int n, int k) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j <= i + k && j < n; j++) {
            if (nums[i] == nums[j]) return true;
        }
    }
    return false;
}
//// v2
bool contains_nearby_duplicate(const int *nums, int n, int k) {
    HashMap last = {0}; /* value -> its last index */
    bool found = false;
    for (int i = 0; i < n && !found; i++) {
        long long *j = map_find(&last, nums[i]);
        found = j && i - *j <= k;
        map_put(&last, nums[i], i);
    }
    map_free(&last);
    return found;
}
//// test
TEST(far_apart_but_within_k) {
    CHECK(contains_nearby_duplicate(INTS(1, 2, 3, 1), 3));
}

TEST(adjacent) {
    CHECK(contains_nearby_duplicate(INTS(1, 0, 1, 1), 1));
}

TEST(too_far) {
    CHECK(!contains_nearby_duplicate(INTS(1, 2, 3, 1, 2, 3), 2));
}
