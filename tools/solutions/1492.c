//// h
/* Returns the k-th smallest divisor of n, or -1 if there are fewer. */
int kth_factor(int n, int k);
//// v1
int kth_factor(int n, int k) {
    for (int d = 1; d <= n; d++) {
        if (n % d == 0 && --k == 0) return d;
    }
    return -1;
}
//// v2
int kth_factor(int n, int k) {
    int d = 1;
    for (; d * d < n; d++) {
        if (n % d == 0 && --k == 0) return d;
    }
    if (d * d > n) d--; /* only an exact root is its own partner */
    for (; d > 0; d--) {
        if (n % d == 0 && --k == 0) return n / d;
    }
    return -1;
}
//// test
TEST(examples) {
    CHECK_INT(3, kth_factor(12, 3));
    CHECK_INT(7, kth_factor(7, 2));
    CHECK_INT(-1, kth_factor(4, 4));
    CHECK_INT(1, kth_factor(1, 1));
    CHECK_INT(4, kth_factor(16, 3));
    CHECK_INT(1000, kth_factor(1000, 16));
    CHECK_INT(12, kth_factor(12, 6));
}
