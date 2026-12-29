#include "first_and_last_position.h"

void search_range(const int *nums, int n, int target, int out[2]) {
    out[0] = out[1] = -1;
    for (int i = 0; i < n; i++) {
        if (nums[i] != target) continue;
        if (out[0] < 0) out[0] = i;
        out[1] = i;
    }
}
