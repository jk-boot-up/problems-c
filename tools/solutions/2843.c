//// h
/*
 * Returns how many numbers from low to high (up to 10,000) have an even number of digits and the same digit sum in both
 * halves.
 */
int count_symmetric_integers(int low, int high);
//// v1
int count_symmetric_integers(int low, int high) {
    int total = 0;
    for (int x = low; x <= high; x++) {
        total += x >= 10 && x < 100 && x / 10 == x % 10;
        total += x >= 1000 && x < 10000 && x / 1000 + x / 100 % 10 == x / 10 % 10 + x % 10;
    }
    return total;
}
//// v2
static int digit_sum(int half) { return half / 10 + half % 10; }

/* Returns the number of symmetric integers up to x. */
static int up_to(int x) {
    int total = imin(x, 99) / 11, left = x / 100;
    for (int half = 10; half < imin(left, 100); half++) {
        int s = digit_sum(half);
        total += s <= 9 ? s + 1 : 19 - s;
    }
    if (left < 10 || left >= 100) return total;
    for (int right = 0; right <= x % 100; right++) total += digit_sum(right) == digit_sum(left);
    return total;
}

int count_symmetric_integers(int low, int high) { return up_to(high) - up_to(low - 1); }
//// test
TEST(examples) {
    CHECK_INT(9, count_symmetric_integers(1, 100));
    CHECK_INT(4, count_symmetric_integers(1200, 1230));
    CHECK_INT(624, count_symmetric_integers(1, 10000));
    CHECK_INT(493, count_symmetric_integers(56, 7788));
}
