#include "move_zeroes.h"

#include "util.h"

void move_zeroes(int *nums, int n) {
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] != 0) swap_int(&nums[k++], &nums[i]);
    }
}
