#include "ways_to_make_fair.h"

int ways_to_make_fair(const int *nums, int n) {
    int ways = 0;
    for (int skip = 0; skip < n; skip++) {
        int difference = 0;
        for (int i = 0; i < n; i++) {
            if (i == skip) continue;
            int at = i < skip ? i : i - 1;
            difference += at % 2 == 0 ? nums[i] : -nums[i];
        }
        ways += difference == 0;
    }
    return ways;
}
