#include "house_robber_four.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_capability(const int *nums, int n, int k) {
    size_t size = ((size_t)k + 1) * sizeof(int);
    int *before = xmalloc(size), *last = xmalloc(size), *now = xmalloc(size); /* capability for j houses */
    for (int j = 0; j <= k; j++) before[j] = last[j] = now[j] = j == 0 ? 0 : INT_MAX;
    for (int i = 0; i < n; i++) {
        for (int j = 1; j <= k; j++) now[j] = imin(last[j], imax(nums[i], before[j - 1]));
        int *t = before;
        before = last;
        last = now;
        now = t;
    }
    int result = last[k];
    free(before);
    free(last);
    free(now);
    return result;
}
