#include "minimum_bitwise_array.h"

void min_bitwise_array(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int x = 1;
        while (x < nums[i] && (x | (x + 1)) != nums[i]) x++;
        out[i] = x < nums[i] ? x : -1;
    }
}
