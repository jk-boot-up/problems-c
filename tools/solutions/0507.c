//// h
/* Returns whether num is the sum of its positive divisors without num itself. */
bool check_perfect_number(int num);
//// v1
bool check_perfect_number(int num) {
    int sum = 1;
    for (int d = 2; d * d <= num; d++) {
        if (num % d != 0) continue;
        sum += d;
        if (d * d != num) sum += num / d;
    }
    return num > 1 && sum == num;
}
//// v2
bool check_perfect_number(int num) {
    static const int EXPONENTS[] = {2, 3, 5, 7, 13};
    for (int i = 0; i < 5; i++) {
        int p = EXPONENTS[i];
        if ((1 << (p - 1)) * ((1 << p) - 1) == num) return true;
    }
    return false;
}
//// test
TEST(examples) {
    CHECK(check_perfect_number(28));
    CHECK(!check_perfect_number(7));
    CHECK(check_perfect_number(6));
    CHECK(!check_perfect_number(1));
    CHECK(check_perfect_number(33550336));
    CHECK(!check_perfect_number(99999999));
}
