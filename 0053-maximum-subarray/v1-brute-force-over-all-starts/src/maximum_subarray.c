#include "maximum_subarray.h"

#include <limits.h>

#include "util.h"

int max_sub_array(const int *nums, int n) {
    int best = INT_MIN;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            best = imax(best, sum);
        }
    }
    return best;
}
