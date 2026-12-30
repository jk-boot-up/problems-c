#include "diagonal_sort.h"

#include <stdlib.h>

#include "alloc.h"
#include "heap.h"

void diagonal_sort(int m, int n, int mat[m][n]) {
    Heap *heaps = xcalloc((size_t)(m + n), sizeof *heaps); /* one per diagonal, by row - column + n */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) heap_push(&heaps[r - c + n], mat[r][c], 0, 0);
    }
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) mat[r][c] = (int)heap_pop(&heaps[r - c + n]).key;
    }
    for (int d = 0; d < m + n; d++) heap_free(&heaps[d]);
    free(heaps);
}
