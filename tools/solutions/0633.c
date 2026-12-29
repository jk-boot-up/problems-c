//// h
/* Returns whether c >= 0 is a sum of two square numbers; 0 is a square, too. */
bool judge_square_sum(int c);
//// v1
bool judge_square_sum(int c) {
    for (int p = 2; (long long)p * p <= c; p++) {
        int exponent = 0;
        for (; c % p == 0; c /= p) exponent++;
        if (p % 4 == 3 && exponent % 2 == 1) return false;
    }
    return c % 4 != 3;
}
//// v2
bool judge_square_sum(int c) {
    long long a = 0, b = (long long)sqrt(c);
    while (a <= b) {
        long long sum = a * a + b * b;
        if (sum == c) return true;
        if (sum < c) a++; else b--;
    }
    return false;
}
//// test
TEST(examples) {
    CHECK(judge_square_sum(5));
    CHECK(!judge_square_sum(3));
    CHECK(judge_square_sum(0));
    CHECK(judge_square_sum(4));
    CHECK(judge_square_sum(2147483600));
    CHECK(!judge_square_sum(2147483647));
}
