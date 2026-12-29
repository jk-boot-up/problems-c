#include "maximum_xor_product.h"

__extension__ typedef unsigned __int128 Wide;

int maximum_xor_product(long long a, long long b, int n) {
    Wide best = 0;
    for (long long x = 0; x < 1LL << n; x++) {
        Wide product = (Wide)(a ^ x) * (Wide)(b ^ x);
        if (product > best) best = product;
    }
    return (int)(best % 1000000007);
}
