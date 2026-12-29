#include "largest_at_least_twice.h"

int dominant_index(const int *nums, int n) {
    for (int i = 0; i < n; i++) {
        int j = 0;
        while (j < n && (j == i || nums[i] >= 2 * nums[j])) j++;
        if (j == n) return i;
    }
    return -1;
}
