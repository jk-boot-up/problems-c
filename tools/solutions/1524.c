//// h
/* Returns the number of contiguous parts with an odd sum, modulo 1,000,000,007. */
int num_of_subarrays(const int *arr, int n);
//// v1
int num_of_subarrays(const int *arr, int n) {
    long long total = 0;
    for (int i = 0; i < n; i++) {
        int parity = 0;
        for (int j = i; j < n; j++) {
            parity = (parity + arr[j]) % 2;
            total += parity;
        }
    }
    return (int)(total % 1000000007);
}
//// v2
int num_of_subarrays(const int *arr, int n) {
    int seen[] = {1, 0}, parity = 0; /* number of even and odd prefix sums */
    long long total = 0;
    for (int i = 0; i < n; i++) {
        parity = (parity + arr[i]) % 2;
        total += seen[1 - parity];
        seen[parity]++;
    }
    return (int)(total % 1000000007);
}
//// test
TEST(examples) {
    CHECK_INT(4, num_of_subarrays(INTS(1, 3, 5)));
    CHECK_INT(0, num_of_subarrays(INTS(2, 4, 6)));
    CHECK_INT(16, num_of_subarrays(INTS(1, 2, 3, 4, 5, 6, 7)));
}
