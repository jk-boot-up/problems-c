#include "kth_smallest_in_matrix.h"

#include "heap.h"

int kth_smallest(int n, int matrix[n][n], int k) {
    Heap heap = {0}; /* the next number of each row, together with its cell */
    for (int r = 0; r < n; r++) heap_push(&heap, matrix[r][0], 0, r * n);
    while (--k > 0) {
        int cell = (int)heap_pop(&heap).value, r = cell / n, c = cell % n;
        if (c + 1 < n) heap_push(&heap, matrix[r][c + 1], 0, cell + 1);
    }
    int result = (int)heap_top(&heap).key;
    heap_free(&heap);
    return result;
}
