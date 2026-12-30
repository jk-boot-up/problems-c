#include "path_with_minimum_effort.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int minimum_effort_path(int m, int n, int heights[m][n]) {
    int *effort = xmalloc((size_t)(m * n) * sizeof *effort), result = 0;
    for (int i = 0; i < m * n; i++) effort[i] = INT_MAX;
    effort[0] = 0;
    Heap heap = {0}; /* effort and cell */
    heap_push(&heap, 0, 0, 0);
    while (heap.len > 0) {
        HeapItem top = heap_pop(&heap);
        int e = (int)top.key, cell = (int)top.value, row = cell / n, column = cell % n;
        if (e > effort[cell]) continue; /* a better way was found later */
        if (cell == m * n - 1) {
            result = e;
            break;
        }
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = column + DIRS[d][1];
            if (r < 0 || c < 0 || r >= m || c >= n) continue;
            int next = imax(e, abs(heights[r][c] - heights[row][column]));
            if (next >= effort[r * n + c]) continue;
            effort[r * n + c] = next;
            heap_push(&heap, next, 0, r * n + c);
        }
    }
    free(effort);
    heap_free(&heap);
    return result;
}
