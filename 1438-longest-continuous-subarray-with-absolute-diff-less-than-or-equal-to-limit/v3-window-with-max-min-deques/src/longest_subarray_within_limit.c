#include "longest_subarray_within_limit.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int longest_subarray(const int *nums, int n, int limit) {
    size_t size = (size_t)n * sizeof(int);
    int *max_queue = xmalloc(size), *min_queue = xmalloc(size); /* falling and rising numbers of the window */
    int max_head = 0, max_tail = 0, min_head = 0, min_tail = 0, lo = 0, best = 0;
    for (int hi = 0; hi < n; hi++) {
        while (max_tail > max_head && max_queue[max_tail - 1] < nums[hi]) max_tail--;
        while (min_tail > min_head && min_queue[min_tail - 1] > nums[hi]) min_tail--;
        max_queue[max_tail++] = min_queue[min_tail++] = nums[hi];
        while (max_queue[max_head] - min_queue[min_head] > limit) {
            if (max_queue[max_head] == nums[lo]) max_head++;
            if (min_queue[min_head] == nums[lo]) min_head++;
            lo++;
        }
        best = imax(best, hi - lo + 1);
    }
    free(max_queue);
    free(min_queue);
    return best;
}
