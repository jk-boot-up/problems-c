#include "make_array_increasing.h"

#include "util.h"

int min_operations(const int *nums, int n) {
    int operations = 0, last = 0;
    for (int i = 0; i < n; i++) {
        last = imax(nums[i], last + 1);
        operations += last - nums[i];
    }
    return operations;
}
