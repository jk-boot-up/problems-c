#include "tallest_billboard.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int tallest_billboard(const int *rods, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += rods[i];
    size_t size = ((size_t)total + 1) * sizeof(int);
    int *low = xmalloc(size), *before = xmalloc(size); /* tallest lower support for each difference, or -1 */
    for (int d = 0; d <= total; d++) low[d] = d == 0 ? 0 : -1;
    for (int i = 0; i < n; i++) {
        int rod = rods[i];
        memcpy(before, low, size);
        for (int d = 0; d + rod <= total; d++) {
            if (before[d] < 0) continue;
            low[d + rod] = imax(low[d + rod], before[d]);
            int e = abs(d - rod);
            low[e] = imax(low[e], before[d] + imin(d, rod));
        }
    }
    int result = low[0];
    free(low);
    free(before);
    return result;
}
