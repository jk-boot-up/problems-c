#include "equal_digit_sum.h"

#include "util.h"

int maximum_sum(const int *nums, int n) {
    int largest[82] = {0}, best = -1; /* by the sum of the digits */
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int rest = nums[i]; rest > 0; rest /= 10) sum += rest % 10;
        if (largest[sum] > 0) best = imax(best, largest[sum] + nums[i]);
        largest[sum] = imax(largest[sum], nums[i]);
    }
    return best;
}
