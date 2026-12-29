//// h
/* One number makes up half of the array, all others occur once. Returns the repeated number. */
int repeated_n_times(const int *nums, int count);
//// v1
int repeated_n_times(const int *nums, int count) {
    HashMap seen = {0};
    int i = 0;
    while (i < count - 1 && map_add(&seen, nums[i])) i++;
    map_free(&seen);
    return nums[i];
}
//// v2
int repeated_n_times(const int *nums, int count) {
    for (int i = 1; i < count; i++) {
        for (int j = imax(0, i - 3); j < i; j++) {
            if (nums[i] == nums[j]) return nums[i];
        }
    }
    return -1;
}
//// test
TEST(examples) {
    CHECK_INT(3, repeated_n_times(INTS(1, 2, 3, 3)));
    CHECK_INT(2, repeated_n_times(INTS(2, 1, 2, 5, 3, 2)));
    CHECK_INT(5, repeated_n_times(INTS(5, 1, 5, 2, 5, 3, 5, 4)));
    CHECK_INT(9, repeated_n_times(INTS(9, 5, 6, 9)));
}
