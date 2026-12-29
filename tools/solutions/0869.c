//// h
/* Returns whether the digits of n >= 1 can be put in an order, without a leading zero, that gives a power of two. */
bool reordered_power_of_2(int n);
//// v1
static bool build(const char *digits, int size, bool *used, int placed, long long number) {
    if (placed == size) return (number & (number - 1)) == 0;
    for (int i = 0; i < size; i++) {
        if (used[i] || (placed == 0 && digits[i] == '0')) continue;
        used[i] = true;
        if (build(digits, size, used, placed + 1, 10 * number + digits[i] - '0')) return true;
        used[i] = false;
    }
    return false;
}

bool reordered_power_of_2(int n) {
    char digits[12];
    bool used[12] = {false};
    int size = snprintf(digits, sizeof digits, "%d", n);
    return build(digits, size, used, 0, 0);
}
//// v2
/* Returns the sum of 10^d over all digits d. */
static long long signature(long long x) {
    long long counts = 0;
    for (; x > 0; x /= 10) {
        long long place = 1;
        for (long long d = x % 10; d > 0; d--) place *= 10;
        counts += place;
    }
    return counts;
}

bool reordered_power_of_2(int n) {
    long long wanted = signature(n);
    for (int bit = 0; bit < 31; bit++) {
        if (signature(1LL << bit) == wanted) return true;
    }
    return false;
}
//// test
TEST(examples) {
    CHECK(reordered_power_of_2(1));
    CHECK(!reordered_power_of_2(10));
    CHECK(reordered_power_of_2(61));
    CHECK(reordered_power_of_2(821));
    CHECK(!reordered_power_of_2(1000000000));
}
