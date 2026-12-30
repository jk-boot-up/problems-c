#include "k_weakest_rows.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static int soldiers(const int *row, int n) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (row[mid] == 1) lo = mid + 1; else hi = mid;
    }
    return lo;
}

void k_weakest_rows(int m, int n, int mat[m][n], int k, int *out) {
    int *key = xmalloc((size_t)m * sizeof *key);
    for (int i = 0; i < m; i++) key[i] = soldiers(mat[i], n) * m + i;
    sort_ints(key, m);
    for (int i = 0; i < k; i++) out[i] = key[i] % m;
    free(key);
}
