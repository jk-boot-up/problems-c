#include "hills_and_valleys.h"

int count_hill_valley(const int *nums, int n) {
    int count = 0;
    for (int i = 1; i < n; i++) {
        if (nums[i] == nums[i - 1]) continue;
        int right = i;
        while (right < n && nums[right] == nums[i]) right++;
        if (right == n) break;
        count += (nums[i - 1] < nums[i]) == (nums[right] < nums[i]);
    }
    return count;
}
