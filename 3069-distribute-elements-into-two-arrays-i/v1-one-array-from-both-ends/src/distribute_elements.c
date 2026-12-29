#include "distribute_elements.h"

#include "util.h"

void result_array(const int *nums, int n, int *out) {
    int left = 0, right = n - 1;
    out[left] = nums[0];
    out[right] = nums[1];
    for (int i = 2; i < n; i++) {
        if (out[left] > out[right]) out[++left] = nums[i];
        else out[--right] = nums[i];
    }
    for (int i = right, j = n - 1; i < j; i++, j--) swap_int(&out[i], &out[j]);
}
