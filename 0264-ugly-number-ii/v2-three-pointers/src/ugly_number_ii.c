#include "ugly_number_ii.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int nth_ugly_number(int n) {
    long long *ugly = xmalloc((size_t)n * sizeof *ugly);
    int i2 = 0, i3 = 0, i5 = 0;
    ugly[0] = 1;
    for (int k = 1; k < n; k++) {
        long long a = ugly[i2] * 2, b = ugly[i3] * 3, c = ugly[i5] * 5, next = lmin(a, lmin(b, c));
        ugly[k] = next;
        if (next == a) i2++;
        if (next == b) i3++;
        if (next == c) i5++;
    }
    int result = (int)ugly[n - 1];
    free(ugly);
    return result;
}
