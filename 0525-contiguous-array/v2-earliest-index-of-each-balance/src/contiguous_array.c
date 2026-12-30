#include "contiguous_array.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int find_max_length(const int *nums, int n) {
    int *first = xmalloc((size_t)(2 * n + 1) * sizeof *first); /* where each balance occurred first; n stands for 0 */
    for (int i = 0; i <= 2 * n; i++) first[i] = -2;           /* not yet */
    first[n] = -1;
    int balance = n, best = 0;
    for (int i = 0; i < n; i++) {
        balance += nums[i] == 1 ? 1 : -1;
        if (first[balance] == -2) first[balance] = i;
        else best = imax(best, i - first[balance]);
    }
    free(first);
    return best;
}
