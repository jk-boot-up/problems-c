//// h
/* Returns how many of the positive numbers have an even number of digits. */
int find_numbers(const int *nums, int n);
//// v1
int find_numbers(const int *nums, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        char text[12];
        if (snprintf(text, sizeof text, "%d", nums[i]) % 2 == 0) count++; /* snprintf returns the length */
    }
    return count;
}
//// v2
int find_numbers(const int *nums, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        int digits = 0;
        for (int x = nums[i]; x > 0; x /= 10) digits++;
        if (digits % 2 == 0) count++;
    }
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_numbers(INTS(12, 345, 2, 6, 7896)));
    CHECK_INT(1, find_numbers(INTS(555, 901, 482, 1771)));
    CHECK_INT(1, find_numbers(INTS(100000)));
}
