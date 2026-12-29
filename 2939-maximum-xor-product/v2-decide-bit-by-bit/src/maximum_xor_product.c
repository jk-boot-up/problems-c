#include "maximum_xor_product.h"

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
