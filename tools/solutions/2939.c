//// h
/*
 * a and b are below 2^50. Returns the largest (a XOR x) * (b XOR x) for all x from 0 to 2^n - 1, modulo 1,000,000,007 (taken
 * after finding the largest one).
 */
int maximum_xor_product(long long a, long long b, int n);
//// v1
__extension__ typedef unsigned __int128 Wide;

int maximum_xor_product(long long a, long long b, int n) {
    Wide best = 0;
    for (long long x = 0; x < 1LL << n; x++) {
        Wide product = (Wide)(a ^ x) * (Wide)(b ^ x);
        if (product > best) best = product;
    }
    return (int)(best % 1000000007);
}
//// v2
int maximum_xor_product(long long a, long long b, int n) {
    long long p = a >> n << n, q = b >> n << n; /* the bits that cannot be changed */
    for (int i = n - 1; i >= 0; i--) {
        long long bit = 1LL << i;
        if ((a & bit) == (b & bit)) {
            p |= bit;
            q |= bit;
        } else if (p < q) {
            p |= bit;
        } else {
            q |= bit;
        }
    }
    const int mod = 1000000007;
    return (int)(p % mod * (q % mod) % mod);
}
//// sub
so they are compared as `BigInteger`. => so they are compared as 128-bit integers, which GCC and Clang offer.
//// test
TEST(examples) {
    CHECK_INT(98, maximum_xor_product(12, 5, 4));
    CHECK_INT(930, maximum_xor_product(6, 7, 5));
    CHECK_INT(12, maximum_xor_product(1, 6, 3));
    CHECK_INT(30, maximum_xor_product(5, 6, 0));
}
