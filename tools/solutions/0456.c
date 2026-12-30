//// h
/* Returns whether there are i < j < k with nums[i] < nums[k] < nums[j]. */
bool find132pattern(const int *nums, int n);
//// v1
bool find132pattern(const int *nums, int n) {
    int min = INT_MAX;
    for (int j = 0; j < n; j++) {
        min = imin(min, nums[j]);
        for (int k = j + 1; k < n; k++) {
            if (min < nums[k] && nums[k] < nums[j]) return true;
        }
    }
    return false;
}
//// v2
bool find132pattern(const int *nums, int n) {
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0;
    long long third = LLONG_MIN; /* the best "2" that has a larger number in front */
    bool found = false;
    for (int i = n - 1; i >= 0 && !found; i--) {
        found = nums[i] < third;
        while (size > 0 && stack[size - 1] < nums[i]) third = stack[--size];
        stack[size++] = nums[i];
    }
    free(stack);
    return found;
}
//// test
TEST(examples) {
    CHECK(!find132pattern(INTS(1, 2, 3, 4)));
    CHECK(find132pattern(INTS(3, 1, 4, 2)));
    CHECK(find132pattern(INTS(-1, 3, 2, 0)));
    CHECK(!find132pattern(INTS(1, 0, 1, -4, -3)));
    CHECK(find132pattern(INTS(3, 5, 0, 3, 4)));
    CHECK(!find132pattern(INTS(1)));
    CHECK(!find132pattern(INTS(INT_MIN, INT_MIN)));
}
