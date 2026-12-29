//// h
/* Returns how many odd numbers there are from low to high (0 <= low <= high <= 10^9). */
int count_odds(int low, int high);
//// v1
int count_odds(int low, int high) {
    int count = 0;
    for (int x = low | 1; x <= high; x += 2) count++;
    return count;
}
//// v2
int count_odds(int low, int high) {
    return (high + 1) / 2 - low / 2;
}
//// test
TEST(count) {
    CHECK_INT(3, count_odds(3, 7));
    CHECK_INT(1, count_odds(8, 10));
    CHECK_INT(0, count_odds(0, 0));
    CHECK_INT(1, count_odds(1, 1));
    CHECK_INT(0, count_odds(2, 2));
    CHECK_INT(5000000, count_odds(0, 10000000));
    CHECK_INT(1, count_odds(999999999, 1000000000));
}
