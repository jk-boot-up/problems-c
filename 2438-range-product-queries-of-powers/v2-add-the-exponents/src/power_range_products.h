#ifndef POWER_RANGE_PRODUCTS_H
#define POWER_RANGE_PRODUCTS_H

/*
 * n is the sum of different powers of 2; take them in ascending order. Writes for each of the count queries {left, right}
 * the product of the powers with these indices to out, modulo 1,000,000,007.
 */
void product_queries(int n, int (*queries)[2], int count, int *out);

#endif
