//// h
/*
 * n is the sum of different powers of 2; take them in ascending order. Writes for each of the count queries {left, right}
 * the product of the powers with these indices to out, modulo 1,000,000,007.
 */
void product_queries(int n, int (*queries)[2], int count, int *out);
//// v1
void product_queries(int n, int (*queries)[2], int count, int *out) {
    int powers[31], size = 0;
    for (int rest = n; rest > 0; rest &= rest - 1) powers[size++] = rest & -rest;
    for (int i = 0; i < count; i++) {
        long long product = 1;
        for (int j = queries[i][0]; j <= queries[i][1]; j++) product = product * powers[j] % 1000000007;
        out[i] = (int)product;
    }
}
//// v2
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
//// test
TEST(examples) {
    int out[3];
    product_queries(15, ROWS(2, {0, 1}, {2, 2}, {0, 3}), out);
    CHECK_ARR(out, 3, 2, 4, 64);
    product_queries(2, ROWS(2, {0, 0}), out);
    CHECK_ARR(out, 1, 2);
    product_queries(9, ROWS(2, {0, 1}), out);
    CHECK_ARR(out, 1, 8);
    product_queries(508562502, ROWS(2, {0, 10}), out);
    CHECK_ARR(out, 1, 162830473);
}
