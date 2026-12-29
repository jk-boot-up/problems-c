//// h
/* One operation adds or subtracts a power of 2. Returns the fewest operations to get from n (1 to 100,000) to 0. */
int min_operations(int n);
//// v1
int min_operations(int n) {
    while (n % 2 == 0) n /= 2;
    if (n == 1) return 1;
    return 1 + imin(min_operations(n + 1), min_operations(n - 1));
}
//// v2
int min_operations(int n) {
    int operations = 0;
    while (n > 0) {
        if (n % 2 == 0) {
            n /= 2;
            continue;
        }
        n += n % 4 == 3 ? 1 : -1;
        operations++;
    }
    return operations;
}
//// v3
int min_operations(int n) {
    return __builtin_popcount((unsigned)(n ^ 3 * n));
}
//// test
TEST(examples) {
    CHECK_INT(3, min_operations(39));
    CHECK_INT(3, min_operations(54));
    CHECK_INT(1, min_operations(64));
    CHECK_INT(2, min_operations(7));
}
