//// h
/* Writes to out[i] the price i minus the first later price that is not higher, if there is one. */
void final_prices(const int *prices, int n, int *out);
//// v1
void final_prices(const int *prices, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int j = i + 1;
        while (j < n && prices[j] > prices[i]) j++;
        out[i] = j < n ? prices[i] - prices[j] : prices[i];
    }
}
//// v2
void final_prices(const int *prices, int n, int *out) {
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0; /* indices that still wait for a discount */
    for (int j = 0; j < n; j++) {
        out[j] = prices[j];
        while (size > 0 && prices[stack[size - 1]] >= prices[j]) out[stack[--size]] -= prices[j];
        stack[size++] = j;
    }
    free(stack);
}
//// test
TEST(examples) {
    int out[5];
    final_prices(INTS(8, 4, 6, 2, 3), out);
    CHECK_ARR(out, 5, 4, 2, 4, 2, 3);
    final_prices(INTS(1, 2, 3, 4, 5), out);
    CHECK_ARR(out, 5, 1, 2, 3, 4, 5);
    final_prices(INTS(10, 1, 1, 6), out);
    CHECK_ARR(out, 4, 9, 0, 1, 6);
}
