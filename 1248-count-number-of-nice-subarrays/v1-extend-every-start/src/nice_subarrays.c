#include "nice_subarrays.h"

int number_of_subarrays(const int *nums, int n, int k) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        int odd = 0;
        for (int j = i; j < n && odd <= k; j++) {
            odd += nums[j] % 2;
            total += odd == k;
        }
    }
    return total;
}
