//// h
/* One operation replaces a number by two positive ones with the same sum. Returns the fewest operations to sort the array. */
long long minimum_replacement(const int *nums, int n);
//// v1
long long minimum_replacement(const int *nums, int n) {
    long long operations = 0;
    int limit = nums[n - 1]; /* no part on the left may be larger */
    for (int i = n - 2; i >= 0; i--) {
        int parts = 1;
        while (nums[i] > (long long)parts * limit) parts++;
        operations += parts - 1;
        limit = nums[i] / parts;
    }
    return operations;
}
//// v2
long long minimum_replacement(const int *nums, int n) {
    long long operations = 0;
    int limit = nums[n - 1]; /* no part on the left may be larger */
    for (int i = n - 2; i >= 0; i--) {
        int parts = (nums[i] + limit - 1) / limit; /* rounded up */
        operations += parts - 1;
        limit = nums[i] / parts;
    }
    return operations;
}
//// test
TEST(examples) {
    CHECK_INT(2, minimum_replacement(INTS(3, 9, 3)));
    CHECK_INT(0, minimum_replacement(INTS(1, 2, 3, 4, 5)));
    CHECK_INT(6, minimum_replacement(INTS(12, 9, 7, 6, 17, 19, 21)));
    CHECK_INT(99999, minimum_replacement(INTS(100000, 1)));
}
