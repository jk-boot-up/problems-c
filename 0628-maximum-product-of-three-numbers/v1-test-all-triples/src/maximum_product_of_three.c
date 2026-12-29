#include "maximum_product_of_three.h"

#include <limits.h>

#include "util.h"

int maximum_product(const int *nums, int n) {
    int best = INT_MIN;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) best = imax(best, nums[i] * nums[j] * nums[k]);
        }
    }
    return best;
}
