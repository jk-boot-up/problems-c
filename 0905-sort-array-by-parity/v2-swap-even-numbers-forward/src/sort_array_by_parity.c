#include "sort_array_by_parity.h"

#include "util.h"

void sort_array_by_parity(int *nums, int n) {
    int even = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] % 2 == 0) swap_int(&nums[i], &nums[even++]);
    }
}
