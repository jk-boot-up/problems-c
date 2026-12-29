#include "maximum_absolute_sum.h"

#include "util.h"

int max_absolute_sum(const int *nums, int n) {
    int high = 0, low = 0, best = 0; /* largest and smallest sum of a part that ends here */
    for (int i = 0; i < n; i++) {
        high = imax(0, high + nums[i]);
        low = imin(0, low + nums[i]);
        best = imax(best, imax(high, -low));
    }
    return best;
}
