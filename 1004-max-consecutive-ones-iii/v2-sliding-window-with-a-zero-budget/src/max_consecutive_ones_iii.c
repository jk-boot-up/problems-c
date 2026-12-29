#include "max_consecutive_ones_iii.h"

#include "util.h"

int longest_ones(const int *nums, int n, int k) {
    int left = 0, zeros = 0, best = 0;
    for (int right = 0; right < n; right++) {
        if (nums[right] == 0) zeros++;
        while (zeros > k) {
            if (nums[left++] == 0) zeros--;
        }
        best = imax(best, right - left + 1);
    }
    return best;
}
