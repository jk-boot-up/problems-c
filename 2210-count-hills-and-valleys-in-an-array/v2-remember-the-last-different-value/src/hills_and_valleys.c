#include "hills_and_valleys.h"

int count_hill_valley(const int *nums, int n) {
    int count = 0, left = nums[0];
    for (int i = 1; i < n - 1; i++) {
        int x = nums[i], right = nums[i + 1];
        if (x == right) continue;
        count += (left < x && right < x) || (left > x && right > x);
        left = x;
    }
    return count;
}
