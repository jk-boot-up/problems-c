#include "minimize_max_pair_difference.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int minimize_max(const int *nums, int n, int p) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    size_t size = ((size_t)p + 1) * sizeof(int);
    int *before = xmalloc(size), *last = xmalloc(size), *now = xmalloc(size); /* rows for i - 2, i - 1 and i numbers */
    for (int j = 0; j <= p; j++) before[j] = last[j] = now[j] = j == 0 ? 0 : INT_MAX;
    for (int i = 1; i < n; i++) {
        for (int j = 1; j <= p; j++) now[j] = imin(last[j], imax(sorted[i] - sorted[i - 1], before[j - 1]));
        int *t = before;
        before = last;
        last = now;
        now = t;
    }
    int result = last[p];
    free(sorted);
    free(before);
    free(last);
    free(now);
    return result;
}
