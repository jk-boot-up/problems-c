#include "n_queens_ii.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

typedef struct {
    int n;
    bool *col, *d1, *d2; /* occupied columns and diagonals */
} Board;

static int place(Board *b, int r) {
    if (r == b->n) return 1;
    int count = 0;
    for (int c = 0; c < b->n; c++) {
        bool *col = &b->col[c], *d1 = &b->d1[r + c], *d2 = &b->d2[r - c + b->n - 1];
        if (*col || *d1 || *d2) continue;
        *col = *d1 = *d2 = true;
        count += place(b, r + 1);
        *col = *d1 = *d2 = false;
    }
    return count;
}

int total_n_queens(int n) {
    bool *flags = xcalloc((size_t)(5 * n), sizeof *flags);
    Board b = {n, flags, flags + n, flags + 3 * n};
    int count = place(&b, 0);
    free(flags);
    return count;
}
