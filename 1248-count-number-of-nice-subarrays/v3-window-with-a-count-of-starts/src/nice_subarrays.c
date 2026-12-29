#include "nice_subarrays.h"

int number_of_subarrays(const int *nums, int n, int k) {
    int left = 0, odd = 0, starts = 0, total = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] % 2 == 1) {
            odd++;
            starts = 0;
        }
        for (; odd == k; starts++) odd -= nums[left++] % 2;
        total += starts;
    }
    return total;
}
