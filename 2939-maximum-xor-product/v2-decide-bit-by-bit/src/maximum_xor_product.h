#ifndef MAXIMUM_XOR_PRODUCT_H
#define MAXIMUM_XOR_PRODUCT_H

/*
 * a and b are below 2^50. Returns the largest (a XOR x) * (b XOR x) for all x from 0 to 2^n - 1, modulo 1,000,000,007 (taken
 * after finding the largest one).
 */
int maximum_xor_product(long long a, long long b, int n);

#endif
