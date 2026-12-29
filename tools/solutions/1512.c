//// h
/* Returns the number of pairs i < j with nums[i] == nums[j]. All numbers are from 1 to 100. */
int num_identical_pairs(const int *nums, int n);
//// v1
int num_identical_pairs(const int *nums, int n) {
    int pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) pairs += nums[i] == nums[j];
    }
    return pairs;
}
//// v2
int num_identical_pairs(const int *nums, int n) {
    int seen[101] = {0}, pairs = 0;
    for (int i = 0; i < n; i++) pairs += seen[nums[i]]++; /* one pair with each equal number before */
    return pairs;
}
//// test
TEST(examples) {
    CHECK_INT(4, num_identical_pairs(INTS(1, 2, 3, 1, 1, 3)));
    CHECK_INT(6, num_identical_pairs(INTS(1, 1, 1, 1)));
    CHECK_INT(0, num_identical_pairs(INTS(1, 2, 3)));
}
