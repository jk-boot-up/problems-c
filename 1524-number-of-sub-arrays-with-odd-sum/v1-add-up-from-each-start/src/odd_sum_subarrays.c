#include "odd_sum_subarrays.h"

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
