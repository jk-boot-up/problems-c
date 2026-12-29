//// h
/* Returns whether three neighbouring numbers (all > 0) are odd. */
bool three_consecutive_odds(const int *arr, int n);
//// v1
bool three_consecutive_odds(const int *arr, int n) {
    for (int i = 2; i < n; i++) {
        if ((arr[i - 2] & arr[i - 1] & arr[i] & 1) == 1) return true;
    }
    return false;
}
//// v2
bool three_consecutive_odds(const int *arr, int n) {
    int run = 0;
    for (int i = 0; i < n && run < 3; i++) run = arr[i] % 2 == 1 ? run + 1 : 0;
    return run == 3;
}
//// test
TEST(examples) {
    CHECK(!three_consecutive_odds(INTS(2, 6, 4, 1)));
    CHECK(three_consecutive_odds(INTS(1, 2, 34, 3, 4, 5, 7, 23, 12)));
    CHECK(!three_consecutive_odds(INTS(1, 1)));
}
