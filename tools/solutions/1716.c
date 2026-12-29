//// h
/*
 * On the first Monday 1 is saved, each day of a week 1 more than the day before, and each Monday 1 more than the last one.
 * Returns the sum after n days.
 */
int total_money(int n);
//// v1
int total_money(int n) {
    int total = 0;
    for (int day = 0; day < n; day++) total += day / 7 + day % 7 + 1;
    return total;
}
//// v2
int total_money(int n) {
    int w = n / 7, d = n % 7;
    return 28 * w + 7 * w * (w - 1) / 2 + d * (w + 1) + d * (d - 1) / 2;
}
//// test
TEST(examples) {
    CHECK_INT(10, total_money(4));
    CHECK_INT(37, total_money(10));
    CHECK_INT(96, total_money(20));
    CHECK_INT(28, total_money(7));
}
