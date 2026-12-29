#include "subarrays_divisible_by_k.h"

int subarrays_div_by_k(const int *nums, int n, int k) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            total += sum % k == 0;
        }
    }
    return total;
}
