#include "min_cost_valid_path.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"

int min_cost(int m, int n, int grid[m][n]) {
    static const int MOVES[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    bool *done = xcalloc((size_t)(m * n), sizeof *done);
    Heap heap = {0}; /* cost and cell */
    HeapItem item = {0};
    heap_push(&heap, 0, 0, 0);
    while ((item = heap_pop(&heap)).value != m * n - 1) {
        int row = (int)item.value / n, col = (int)item.value % n;
        if (done[item.value]) continue;
        done[item.value] = true;
        for (int d = 0; d < 4; d++) {
            int r = row + MOVES[d][0], c = col + MOVES[d][1];
            if (r < 0 || c < 0 || r == m || c == n || done[r * n + c]) continue;
            heap_push(&heap, item.key + (grid[row][col] != d + 1), 0, r * n + c);
        }
    }
    free(done);
    heap_free(&heap);
    return (int)item.key;
}
