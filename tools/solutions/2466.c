//// h
/*
 * A text grows by zero times '0' or by one times '1' in each step. Returns how many texts with a length of low to high
 * exist, modulo 1,000,000,007.
 */
int count_good_strings(int low, int high, int zero, int one);
//// v1
static long long count(int length, int low, int high, int zero, int one) {
    if (length > high) return 0;
    return (length >= low) + count(length + zero, low, high, zero, one) + count(length + one, low, high, zero, one);
}

int count_good_strings(int low, int high, int zero, int one) {
    return (int)(count(0, low, high, zero, one) % 1000000007);
}
//// v2
#define MOD 1000000007

int count_good_strings(int low, int high, int zero, int one) {
    int *ways = xcalloc((size_t)high + 1, sizeof *ways), total = 0; /* texts per length */
    ways[0] = 1;
    for (int length = 1; length <= high; length++) {
        if (length >= zero) ways[length] += ways[length - zero];
        if (length >= one) ways[length] = (ways[length] + ways[length - one]) % MOD;
        if (length >= low) total = (total + ways[length]) % MOD;
    }
    free(ways);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(8, count_good_strings(3, 3, 1, 1));
    CHECK_INT(5, count_good_strings(2, 3, 1, 2));
    CHECK_INT(1, count_good_strings(4, 5, 4, 3));
}
