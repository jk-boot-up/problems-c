#include "maximum_absolute_sum.h"

#include <stdlib.h>

#include "util.h"

int max_absolute_sum(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            best = imax(best, abs(sum));
        }
    }
    return best;
}
