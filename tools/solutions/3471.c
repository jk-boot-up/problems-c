//// h
/* Returns the largest number (from 0 to 50) that lies in exactly one contiguous part of length k, or -1. */
int largest_integer(const int *nums, int n, int k);
//// v1
int largest_integer(const int *nums, int n, int k) {
    int windows[51] = {0}, last[51] = {0}; /* number of windows, and the last one that was counted, from 1 on */
    for (int start = 0; start + k <= n; start++) {
        for (int i = start; i < start + k; i++) {
            if (last[nums[i]] == start + 1) continue;
            last[nums[i]] = start + 1;
            windows[nums[i]]++;
        }
    }
    int best = 50;
    while (best >= 0 && windows[best] != 1) best--;
    return best;
}
//// v2
int largest_integer(const int *nums, int n, int k) {
    int count[51] = {0}, best = -1;
    for (int i = 0; i < n; i++) count[nums[i]]++;
    for (int i = 0; i < n; i++) {
        bool possible = k == n || (count[nums[i]] == 1 && (k == 1 || i == 0 || i == n - 1));
        if (possible) best = imax(best, nums[i]);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(7, largest_integer(INTS(3, 9, 2, 1, 7), 3));
    CHECK_INT(3, largest_integer(INTS(3, 9, 7, 2, 1, 7), 4));
    CHECK_INT(-1, largest_integer(INTS(0, 0), 1));
    CHECK_INT(4, largest_integer(INTS(4, 4), 2));
}
