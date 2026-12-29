#include "arithmetic_slices.h"

int number_of_arithmetic_slices(const int *nums, int n) {
    int count = 0;
    for (int i = 0; i + 2 < n; i++) {
        for (int j = i + 2; j < n && nums[j] - nums[j - 1] == nums[i + 1] - nums[i]; j++) count++;
    }
    return count;
}
