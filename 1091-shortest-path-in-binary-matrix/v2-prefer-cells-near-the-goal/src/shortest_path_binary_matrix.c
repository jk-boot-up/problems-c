#include "shortest_path_binary_matrix.h"

#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

int shortest_path_binary_matrix(int n, int grid[n][n]) {
    if (grid[0][0] == 1 || grid[n - 1][n - 1] == 1) return -1;
    int *length = xcalloc((size_t)(n * n), sizeof *length), result = -1; /* best way to each cell so far, or 0 */
    Heap heap = {0}; /* the length so far plus the fewest steps that are still needed; the length; the cell */
    length[0] = 1;
    heap_push(&heap, n, 1, 0);
    while (heap.len > 0 && result < 0) {
        HeapItem top = heap_pop(&heap);
        int cell = (int)top.value, steps = (int)top.key2, row = cell / n, column = cell % n;
        if (cell == n * n - 1) result = steps;
        if (steps > length[cell]) continue; /* a better way was found later */
        for (int r = imax(0, row - 1); r <= imin(n - 1, row + 1); r++) {
            for (int c = imax(0, column - 1); c <= imin(n - 1, column + 1); c++) {
                int *best = &length[r * n + c];
                if (grid[r][c] == 1 || (*best > 0 && *best <= steps + 1)) continue;
                *best = steps + 1;
                heap_push(&heap, steps + 1 + imax(n - 1 - r, n - 1 - c), steps + 1, r * n + c);
            }
        }
    }
    free(length);
    heap_free(&heap);
    return result;
}
