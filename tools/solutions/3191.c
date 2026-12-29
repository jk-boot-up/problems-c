//// h
/*
 * One operation flips (0 to 1, 1 to 0) three neighbouring numbers. Returns the fewest operations to make all n >= 3 numbers
 * 1, or -1.
 */
int min_operations(const int *nums, int n);
//// v1
int min_operations(const int *nums, int n) {
    int *copy = copy_ints(nums, n), operations = 0;
    for (int i = 0; i + 2 < n; i++) {
        if (copy[i] == 1) continue;
        for (int j = i; j < i + 3; j++) copy[j] ^= 1;
        operations++;
    }
    bool possible = copy[n - 2] == 1 && copy[n - 1] == 1;
    free(copy);
    return possible ? operations : -1;
}
//// v2
int min_operations(const int *nums, int n) {
    int operations = 0, last = 0, before_last = 0; /* whether a group starts one and two places before */
    for (int i = 0; i < n; i++) {
        int now = 1 ^ nums[i] ^ last ^ before_last; /* 1 if a group has to start here */
        if (now == 1 && i + 2 >= n) return -1;
        operations += now;
        before_last = last;
        last = now;
    }
    return operations;
}
//// test
TEST(examples) {
    CHECK_INT(3, min_operations(INTS(0, 1, 1, 1, 0, 0)));
    CHECK_INT(-1, min_operations(INTS(0, 1, 1, 1)));
    CHECK_INT(0, min_operations(INTS(1, 1, 1)));
    CHECK_INT(1, min_operations(INTS(0, 0, 0)));
}
