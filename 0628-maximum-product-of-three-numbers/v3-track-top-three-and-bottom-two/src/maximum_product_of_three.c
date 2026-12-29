#include "maximum_product_of_three.h"

#include <limits.h>

#include "util.h"

int maximum_product(const int *nums, int n) {
    int max1 = INT_MIN, max2 = INT_MIN, max3 = INT_MIN, min1 = INT_MAX, min2 = INT_MAX;
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        if (x > max1) {
            max3 = max2;
            max2 = max1;
            max1 = x;
        } else if (x > max2) {
            max3 = max2;
            max2 = x;
        } else if (x > max3) {
            max3 = x;
        }
        if (x < min1) {
            min2 = min1;
            min1 = x;
        } else if (x < min2) {
            min2 = x;
        }
    }
    return imax(max1 * max2 * max3, min1 * min2 * max1);
}
