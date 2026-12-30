#include "shortest_subarray_at_least_k.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int shortest_subarray(const int *nums, int n, int k) {
    long long *prefix = xcalloc((size_t)n + 1, sizeof *prefix);
    int *starts = xmalloc(((size_t)n + 1) * sizeof *starts), head = 0, tail = 0, best = n + 1;
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + nums[i];
    for (int j = 0; j <= n; j++) {
        while (head < tail && prefix[j] - prefix[starts[head]] >= k) best = imin(best, j - starts[head++]);
        while (head < tail && prefix[starts[tail - 1]] >= prefix[j]) tail--;
        starts[tail++] = j;
    }
    free(prefix);
    free(starts);
    return best > n ? -1 : best;
}
