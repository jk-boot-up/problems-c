//// h
/* Returns how many numbers from 1 to n become another valid number if each digit is turned by 180 degrees. */
int rotated_digits(int n);
//// v1
int rotated_digits(int n) {
    int good = 0;
    for (int i = 1; i <= n; i++) {
        bool valid = true, changed = false;
        for (int x = i; x > 0; x /= 10) {
            int d = x % 10;
            if (d == 3 || d == 4 || d == 7) valid = false;
            if (d == 2 || d == 5 || d == 6 || d == 9) changed = true;
        }
        good += valid && changed;
    }
    return good;
}
//// v2
int rotated_digits(int n) {
    static const int DIGIT[] = {0, 0, 1, 2, 2, 1, 1, 2, 0, 1}; /* 0 stays the same, 1 changes, 2 is not valid */
    int *state = xcalloc((size_t)n + 1, sizeof *state), good = 0;
    for (int i = 1; i <= n; i++) {
        state[i] = imax(state[i / 10], DIGIT[i % 10]);
        good += state[i] == 1;
    }
    free(state);
    return good;
}
//// test
TEST(examples) {
    CHECK_INT(4, rotated_digits(10));
    CHECK_INT(0, rotated_digits(1));
    CHECK_INT(1, rotated_digits(2));
    CHECK_INT(40, rotated_digits(100));
    CHECK_INT(247, rotated_digits(857));
}
