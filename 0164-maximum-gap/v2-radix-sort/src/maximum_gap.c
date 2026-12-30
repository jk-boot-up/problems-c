#include "maximum_gap.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int maximum_gap(const int *nums, int n) {
    enum { SIZE = 1 << 16 };
    int *a = copy_ints(nums, n), *out = xmalloc((size_t)n * sizeof *out), gap = 0;
    for (int shift = 0; shift < 32; shift += 16) {
        int *start = xcalloc(SIZE + 1, sizeof *start); /* where the numbers with each digit begin */
        for (int i = 0; i < n; i++) start[(a[i] >> shift & 0xffff) + 1]++;
        for (int d = 1; d <= SIZE; d++) start[d] += start[d - 1];
        for (int i = 0; i < n; i++) out[start[a[i] >> shift & 0xffff]++] = a[i];
        free(start);
        int *t = a;
        a = out;
        out = t;
    }
    for (int i = 1; i < n; i++) gap = imax(gap, a[i] - a[i - 1]);
    free(a);
    free(out);
    return gap;
}
