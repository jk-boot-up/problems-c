#include "maximum_average_subarray.h"

#include <limits.h>

#include "util.h"

double find_max_average(const int *nums, int n, int k) {
    int best = INT_MIN;
    for (int start = 0; start + k <= n; start++) {
        int sum = 0;
        for (int i = start; i < start + k; i++) sum += nums[i];
        best = imax(best, sum);
    }
    return (double)best / k;
}
