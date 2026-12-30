#include "sliding_window_maximum.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

Vec max_sliding_window(const int *nums, int n, int k) {
    Vec out = {0};
    int *deque = xmalloc((size_t)n * sizeof *deque); /* indices, their values falling from front to back */
    int front = 0, back = 0;
    for (int i = 0; i < n; i++) {
        while (back > front && nums[deque[back - 1]] <= nums[i]) back--;
        deque[back++] = i;
        if (deque[front] <= i - k) front++;
        if (i >= k - 1) vec_push(&out, nums[deque[front]]);
    }
    free(deque);
    return out;
}
