#include "power_range_products.h"

void product_queries(int n, int (*queries)[2], int count, int *out) {
    int powers[31], size = 0;
    for (int rest = n; rest > 0; rest &= rest - 1) powers[size++] = rest & -rest;
    for (int i = 0; i < count; i++) {
        long long product = 1;
        for (int j = queries[i][0]; j <= queries[i][1]; j++) product = product * powers[j] % 1000000007;
        out[i] = (int)product;
    }
}
