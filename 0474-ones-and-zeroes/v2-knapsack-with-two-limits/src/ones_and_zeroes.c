#include "ones_and_zeroes.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int find_max_form(char *const *strs, int count, int m, int n) {
    int (*best)[n + 1] = xcalloc((size_t)m + 1, sizeof *best); /* best[i][j]: with at most i zeros and j ones */
    for (int s = 0; s < count; s++) {
        int zeros = 0, ones = 0;
        for (const char *c = strs[s]; *c; c++) *(*c == '0' ? &zeros : &ones) += 1;
        for (int i = m; i >= zeros; i--) {
            for (int j = n; j >= ones; j--) best[i][j] = imax(best[i][j], best[i - zeros][j - ones] + 1);
        }
    }
    int result = best[m][n];
    free(best);
    return result;
}
