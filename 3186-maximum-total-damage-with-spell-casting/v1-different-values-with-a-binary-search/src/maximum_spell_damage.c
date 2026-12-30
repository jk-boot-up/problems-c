#include "maximum_spell_damage.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

long long maximum_total_damage(const int *power, int n) {
    int *sorted = copy_ints(power, n), *values = xmalloc((size_t)n * sizeof *values), size = 0; /* the different values */
    long long *best = xcalloc((size_t)n + 1, sizeof *best); /* best[k]: with the first k values */
    sort_ints(sorted, n);
    for (int i = 0, j; i < n; i = j) {
        int d = sorted[i];
        for (j = i; j < n && sorted[j] == d;) j++;
        int lo = 0, hi = size; /* search the number of values up to d - 3 */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (values[mid] <= d - 3) lo = mid + 1; else hi = mid;
        }
        values[size++] = d;
        best[size] = lmax(best[size - 1], best[lo] + (long long)(j - i) * d);
    }
    long long result = best[size];
    free(sorted);
    free(values);
    free(best);
    return result;
}
