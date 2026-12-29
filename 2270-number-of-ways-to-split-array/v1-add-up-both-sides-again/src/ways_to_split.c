#include "ways_to_split.h"

int ways_to_split_array(const int *nums, int n) {
    int ways = 0;
    for (int i = 0; i < n - 1; i++) {
        long long difference = 0;
        for (int j = 0; j < n; j++) difference += j <= i ? nums[j] : -nums[j];
        ways += difference >= 0;
    }
    return ways;
}
