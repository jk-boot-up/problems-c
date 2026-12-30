//// h
/*
 * Returns the number of pairs i < j with nums[i] + rev(nums[j]) == nums[j] + rev(nums[i]), modulo 1,000,000,007; rev
 * reverses the digits.
 */
int count_nice_pairs(const int *nums, int n);
//// v1
static long long reverse(int x) {
    long long reversed = 0;
    for (; x > 0; x /= 10) reversed = 10 * reversed + x % 10;
    return reversed;
}

int count_nice_pairs(const int *nums, int n) {
    long long *reversed = xmalloc((size_t)n * sizeof *reversed), pairs = 0;
    for (int i = 0; i < n; i++) reversed[i] = reverse(nums[i]);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) pairs += nums[i] + reversed[j] == nums[j] + reversed[i];
    }
    free(reversed);
    return (int)(pairs % 1000000007);
}
//// v2
static long long reverse(int x) {
    long long reversed = 0;
    for (; x > 0; x /= 10) reversed = 10 * reversed + x % 10;
    return reversed;
}

int count_nice_pairs(const int *nums, int n) {
    HashMap seen = {0}; /* x - rev(x) -> how often */
    long long pairs = 0;
    for (int i = 0; i < n; i++) pairs += (*map_at(&seen, nums[i] - reverse(nums[i])))++;
    map_free(&seen);
    return (int)(pairs % 1000000007);
}
//// test
TEST(examples) {
    CHECK_INT(2, count_nice_pairs(INTS(42, 11, 1, 97)));
    CHECK_INT(4, count_nice_pairs(INTS(13, 10, 35, 24, 76)));
    CHECK_INT(0, count_nice_pairs(INTS(12)));
}
