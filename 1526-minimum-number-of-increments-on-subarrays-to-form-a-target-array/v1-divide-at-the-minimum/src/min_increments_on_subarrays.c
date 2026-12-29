#include "min_increments_on_subarrays.h"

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
