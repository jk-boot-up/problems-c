//// h
/* Returns the largest number of three equal digits that occurs in num, or "". The result is a constant string. */
const char *largest_good_integer(const char *num);
//// v1
const char *largest_good_integer(const char *num) {
    static const char *const GOOD[] = {"999", "888", "777", "666", "555", "444", "333", "222", "111", "000"};
    for (int i = 0; i < 10; i++) {
        if (strstr(num, GOOD[i])) return GOOD[i];
    }
    return "";
}
//// v2
const char *largest_good_integer(const char *num) {
    static const char *const GOOD[] = {"000", "111", "222", "333", "444", "555", "666", "777", "888", "999"};
    int best = -1;
    for (int i = 2; num[0] && num[1] && num[i]; i++) {
        if (num[i] == num[i - 1] && num[i] == num[i - 2]) best = imax(best, num[i] - '0');
    }
    return best < 0 ? "" : GOOD[best];
}
//// test
TEST(examples) {
    CHECK_STR("777", largest_good_integer("6777133339"));
    CHECK_STR("000", largest_good_integer("2300019"));
    CHECK_STR("", largest_good_integer("42352338"));
}
