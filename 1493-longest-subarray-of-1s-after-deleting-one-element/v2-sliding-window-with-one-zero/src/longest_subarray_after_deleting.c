#include "longest_subarray_after_deleting.h"

#include "util.h"

int longest_subarray(const int *nums, int n) {
    int left = 0, zeros = 0, best = 0;
    for (int right = 0; right < n; right++) {
        if (nums[right] == 0) zeros++;
        while (zeros > 1) {
            if (nums[left++] == 0) zeros--;
        }
        best = imax(best, right - left); /* one less than the window, for the deleted value */
    }
    return best;
}
