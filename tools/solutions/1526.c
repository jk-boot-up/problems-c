//// h
/* One operation adds 1 to neighbouring numbers. Returns the fewest operations to get from zeros to target (n >= 1). */
int min_number_operations(const int *target, int n);
//// v1
/* All n numbers have already grown to base. */
static int solve(const int *a, int n, int base) {
    if (n <= 0) return 0;
    int low = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] < a[low]) low = i;
    }
    return a[low] - base + solve(a, low, a[low]) + solve(a + low + 1, n - low - 1, a[low]);
}

int min_number_operations(const int *target, int n) {
    return solve(target, n, 0);
}
//// v2
int min_number_operations(const int *target, int n) {
    int operations = target[0];
    for (int i = 1; i < n; i++) operations += imax(0, target[i] - target[i - 1]);
    return operations;
}
//// test
TEST(examples) {
    CHECK_INT(3, min_number_operations(INTS(1, 2, 3, 2, 1)));
    CHECK_INT(4, min_number_operations(INTS(3, 1, 1, 2)));
    CHECK_INT(7, min_number_operations(INTS(3, 1, 5, 4, 2)));
    CHECK_INT(1, min_number_operations(INTS(1, 1, 1, 1)));
}
