//// h
/* Writes n different integers with the sum 0 to out. */
void sum_zero(int n, int *out);
//// v1
void sum_zero(int n, int *out) {
    int i = 0;
    for (int k = 1; k <= n / 2; k++) {
        out[i++] = k;
        out[i++] = -k;
    }
    if (n % 2 == 1) out[i] = 0;
}
//// v2
void sum_zero(int n, int *out) {
    out[n - 1] = 0;
    for (int i = 1; i < n; i++) {
        out[i - 1] = i;
        out[n - 1] -= i;
    }
}
//// test
TEST(valid) {
    int sizes[] = {1, 2, 3, 5, 10, 1000}, a[1000];
    for (int s = 0; s < 6; s++) {
        int n = sizes[s];
        long long sum = 0;
        sum_zero(n, a);
        sort_ints(a, n);
        for (int i = 0; i < n; i++) {
            sum += a[i];
            CHECK(i == 0 || a[i] != a[i - 1]);
        }
        CHECK_INT(0, sum);
    }
}
