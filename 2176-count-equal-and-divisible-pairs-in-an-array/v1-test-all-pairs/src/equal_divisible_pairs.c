#include "equal_divisible_pairs.h"

int count_pairs(const int *nums, int n, int k) {
    int pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) pairs += nums[i] == nums[j] && i * j % k == 0;
    }
    return pairs;
}
