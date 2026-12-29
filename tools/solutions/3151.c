//// h
/* Returns whether any two neighbours are one even and one odd number. All numbers are positive. */
bool is_array_special(const int *nums, int n);
//// v1
bool is_array_special(const int *nums, int n) {
    for (int i = 0; i < n; i++) {
        if ((nums[i] + i) % 2 != nums[0] % 2) return false;
    }
    return true;
}
//// v2
bool is_array_special(const int *nums, int n) {
    for (int i = 1; i < n; i++) {
        if (nums[i] % 2 == nums[i - 1] % 2) return false;
    }
    return true;
}
//// test
TEST(examples) {
    CHECK(is_array_special(INTS(1)));
    CHECK(is_array_special(INTS(2, 1, 4)));
    CHECK(!is_array_special(INTS(4, 3, 1, 6)));
}
