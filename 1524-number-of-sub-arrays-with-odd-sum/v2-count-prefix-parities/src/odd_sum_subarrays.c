#include "odd_sum_subarrays.h"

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
