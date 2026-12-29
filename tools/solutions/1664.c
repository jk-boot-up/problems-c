//// h
/* Returns for how many indices the sums at even and at odd places are equal after removing the number at this index. */
int ways_to_make_fair(const int *nums, int n);
//// v1
int ways_to_make_fair(const int *nums, int n) {
    int ways = 0;
    for (int skip = 0; skip < n; skip++) {
        int difference = 0;
        for (int i = 0; i < n; i++) {
            if (i == skip) continue;
            int at = i < skip ? i : i - 1;
            difference += at % 2 == 0 ? nums[i] : -nums[i];
        }
        ways += difference == 0;
    }
    return ways;
}
//// v2
int ways_to_make_fair(const int *nums, int n) {
    int left[2] = {0}, right[2] = {0}, ways = 0; /* sums at even and odd places on both sides */
    for (int i = 0; i < n; i++) right[i % 2] += nums[i];
    for (int i = 0; i < n; i++) {
        right[i % 2] -= nums[i];
        ways += left[0] + right[1] == left[1] + right[0];
        left[i % 2] += nums[i];
    }
    return ways;
}
//// test
TEST(examples) {
    CHECK_INT(1, ways_to_make_fair(INTS(2, 1, 6, 4)));
    CHECK_INT(3, ways_to_make_fair(INTS(1, 1, 1)));
    CHECK_INT(0, ways_to_make_fair(INTS(1, 2, 3)));
    CHECK_INT(1, ways_to_make_fair(INTS(5)));
}
