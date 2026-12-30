#include "maximum_spell_damage.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

long long maximum_total_damage(const int *power, int n) {
    int *sorted = copy_ints(power, n);
    long long *best = xcalloc((size_t)n + 1, sizeof *best); /* best[i]: with the first i spells */
    sort_ints(sorted, n);
    for (int i = 0, allowed = 0, j; i < n; i = j) {
        for (j = i; j < n && sorted[j] == sorted[i];) j++;
        while (sorted[allowed] < sorted[i] - 2) allowed++;
        best[j] = lmax(best[i], best[allowed] + (long long)(j - i) * sorted[i]);
        for (int k = i + 1; k < j; k++) best[k] = best[i];
    }
    long long result = best[n];
    free(sorted);
    free(best);
    return result;
}
