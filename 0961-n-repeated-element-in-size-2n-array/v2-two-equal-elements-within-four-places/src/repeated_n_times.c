#include "repeated_n_times.h"

#include "util.h"

int repeated_n_times(const int *nums, int count) {
    for (int i = 1; i < count; i++) {
        for (int j = imax(0, i - 3); j < i; j++) {
            if (nums[i] == nums[j]) return nums[i];
        }
    }
    return -1;
}
