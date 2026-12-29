//// h
/*
 * The n numbers stand in a circle. Writes to out[i] the sum of the k numbers after number i, or of the -k numbers before it
 * if k is negative. |k| < n.
 */
void decrypt(const int *code, int n, int k, int *out);
//// v1
void decrypt(const int *code, int n, int k, int *out) {
    int step = (k > 0) - (k < 0);
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        for (int j = 1; j <= abs(k); j++) out[i] += code[(i + j * step + n) % n];
    }
}
//// v2
void decrypt(const int *code, int n, int k, int *out) {
    int from = k > 0 ? 1 : n + k, size = abs(k), sum = 0; /* the window for number 0 */
    for (int i = 0; i < size; i++) sum += code[(from + i) % n];
    for (int i = 0; i < n; i++) {
        out[i] = sum;
        sum += code[(from + size + i) % n] - code[(from + i) % n];
    }
}
//// test
TEST(examples) {
    int out[4];
    decrypt(INTS(5, 7, 1, 4), 3, out);
    CHECK_ARR(out, 4, 12, 10, 16, 13);
    decrypt(INTS(1, 2, 3, 4), 0, out);
    CHECK_ARR(out, 4, 0, 0, 0, 0);
    decrypt(INTS(2, 4, 9, 3), -2, out);
    CHECK_ARR(out, 4, 12, 5, 6, 13);
    decrypt(INTS(7), 0, out);
    CHECK_ARR(out, 1, 0);
}
