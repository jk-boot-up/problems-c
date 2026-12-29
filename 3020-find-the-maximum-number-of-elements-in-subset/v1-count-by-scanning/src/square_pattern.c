#include "square_pattern.h"

#include "util.h"

static int count(const int *nums, int n, long long x) {
    int copies = 0;
    for (int i = 0; i < n; i++) copies += nums[i] == x;
    return copies;
}

int maximum_length(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] == 1) {
            int ones = count(nums, n, 1);
            best = imax(best, ones % 2 == 1 ? ones : ones - 1);
            continue;
        }
        int length = 0, copies;
        for (long long x = nums[i]; (copies = count(nums, n, x)) >= 2; x *= x) length += 2;
        best = imax(best, copies == 1 ? length + 1 : length - 1);
    }
    return best;
}
