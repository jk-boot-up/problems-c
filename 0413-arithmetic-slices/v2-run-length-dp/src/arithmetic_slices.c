#include "arithmetic_slices.h"

int number_of_arithmetic_slices(const int *nums, int n) {
    int total = 0, ending_here = 0;
    for (int i = 2; i < n; i++) {
        if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) total += ++ending_here;
        else ending_here = 0;
    }
    return total;
}
