#include "maximum_erasure_value.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int maximum_unique_subarray(const int *nums, int n) {
    int *prefix = xcalloc((size_t)n + 1, sizeof *prefix), *after = xcalloc(10001, sizeof *after); /* after: last index + 1 */
    int best = 0, from = 0;
    for (int i = 0; i < n; i++) {
        prefix[i + 1] = prefix[i] + nums[i];
        from = imax(from, after[nums[i]]);
        best = imax(best, prefix[i + 1] - prefix[from]);
        after[nums[i]] = i + 1;
    }
    free(prefix);
    free(after);
    return best;
}
