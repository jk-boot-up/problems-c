#include "flip_three_to_ones.h"

int min_operations(const int *nums, int n) {
    int operations = 0, last = 0, before_last = 0; /* whether a group starts one and two places before */
    for (int i = 0; i < n; i++) {
        int now = 1 ^ nums[i] ^ last ^ before_last; /* 1 if a group has to start here */
        if (now == 1 && i + 2 >= n) return -1;
        operations += now;
        before_last = last;
        last = now;
    }
    return operations;
}
