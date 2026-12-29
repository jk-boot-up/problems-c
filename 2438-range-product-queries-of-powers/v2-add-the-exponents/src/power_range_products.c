#include "power_range_products.h"

void product_queries(int n, int (*queries)[2], int count, int *out) {
    enum { LARGEST = 30 * 31 / 2 };                       /* sum of all exponents */
    int prefix[32] = {0}, power[LARGEST + 1], size = 0; /* prefix sums of the exponents; powers of 2 */
    for (int bit = 0; bit < 31; bit++) {
        if ((n >> bit & 1) == 0) continue;
        prefix[size + 1] = prefix[size] + bit;
        size++;
    }
    power[0] = 1;
    for (int i = 1; i <= LARGEST; i++) power[i] = (int)(2LL * power[i - 1] % 1000000007);
    for (int i = 0; i < count; i++) out[i] = power[prefix[queries[i][1] + 1] - prefix[queries[i][0]]];
}
