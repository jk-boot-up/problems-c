//// h
/*
 * Counts the texts of n digits with even digits at even and prime digits at odd indices, modulo 1,000,000,007.
 */
int count_good_numbers(long long n);
//// v1
int count_good_numbers(long long n) {
    long long result = 1;
    for (long long i = 0; i < n; i++) result = result * (i % 2 == 0 ? 5 : 4) % 1000000007;
    return (int)result;
}
//// v2
#define MOD 1000000007

int count_good_numbers(long long n) {
    long long result = n % 2 == 0 ? 1 : 5, base = 20;
    for (long long e = n / 2; e > 0; e /= 2) {
        if (e % 2 == 1) result = result * base % MOD;
        base = base * base % MOD;
    }
    return (int)result;
}
//// test
TEST(examples) {
    CHECK_INT(5, count_good_numbers(1));
    CHECK_INT(400, count_good_numbers(4));
    CHECK_INT(564908303, count_good_numbers(50));
    CHECK_INT(2000, count_good_numbers(5));
}
