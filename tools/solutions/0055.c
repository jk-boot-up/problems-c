//// h
/* nums[i] is the longest jump from place i. Returns whether the last place can be reached from the first. */
bool can_jump(const int *nums, int n);
//// v1
bool can_jump(const int *nums, int n) {
    bool *reachable = xcalloc((size_t)n, sizeof *reachable);
    reachable[0] = true;
    for (int i = 0; i < n; i++) {
        if (!reachable[i]) continue;
        for (int j = i + 1; j < n && j <= i + nums[i]; j++) reachable[j] = true;
    }
    bool last = reachable[n - 1];
    free(reachable);
    return last;
}
//// v2
bool can_jump(const int *nums, int n) {
    int reach = 0;
    for (int i = 0; i < n; i++) {
        if (i > reach) {
            return false;
        }
        reach = imax(reach, i + nums[i]);
        if (reach >= n - 1) {
            return true;
        }
    }
    return true;
}
//// test
TEST(reachable) {
    CHECK(can_jump(INTS(2, 3, 1, 1, 4)));
}

TEST(blocked_by_zero) {
    CHECK(!can_jump(INTS(3, 2, 1, 0, 4)));
}

TEST(single_element) {
    CHECK(can_jump(INTS(0)));
}
