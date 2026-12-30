#include "three_subarrays.h"

#include <stdlib.h>

#include "alloc.h"

void max_sum_of_three_subarrays(const int *nums, int n, int k, int out[3]) {
    int w = n - k + 1, sum = 0, most = 0; /* w: number of windows */
    int *sums = xmalloc((size_t)w * sizeof *sums);
    int *left = xcalloc((size_t)w, sizeof *left), *right = xmalloc((size_t)w * sizeof *right); /* best window up to / from i */
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        if (i >= k) sum -= nums[i - k];
        if (i >= k - 1) sums[i - k + 1] = sum;
    }
    for (int i = 1; i < w; i++) left[i] = sums[i] > sums[left[i - 1]] ? i : left[i - 1];
    right[w - 1] = w - 1;
    for (int i = w - 2; i >= 0; i--) right[i] = sums[i] >= sums[right[i + 1]] ? i : right[i + 1];
    for (int middle = k; middle + k < w; middle++) {
        int l = left[middle - k], r = right[middle + k], total = sums[l] + sums[middle] + sums[r];
        if (total <= most) continue;
        most = total;
        out[0] = l;
        out[1] = middle;
        out[2] = r;
    }
    free(sums);
    free(left);
    free(right);
}
