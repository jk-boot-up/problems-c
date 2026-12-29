#include "set_mismatch.h"

void find_error_nums(const int *nums, int n, int out[2]) {
    for (int x = 1; x <= n; x++) {
        int count = 0;
        for (int i = 0; i < n; i++) count += nums[i] == x;
        if (count == 2) out[0] = x;
        if (count == 0) out[1] = x;
    }
}
