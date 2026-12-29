#include "reverse_pairs.h"

int reverse_pairs(const int *nums, int n) {
    int pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) pairs += nums[i] > 2LL * nums[j];
    }
    return pairs;
}
