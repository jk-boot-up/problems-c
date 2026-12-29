#include "n_queens_ii.h"

static int place(int n, int row, unsigned cols, unsigned diag1, unsigned diag2) {
    if (row == n) return 1;
    int count = 0;
    unsigned open = ~(cols | diag1 | diag2) & ((1u << n) - 1);
    while (open) {
        unsigned bit = open & (~open + 1); /* lowest free column */
        open -= bit;
        count += place(n, row + 1, cols | bit, (diag1 | bit) << 1, (diag2 | bit) >> 1);
    }
    return count;
}

int total_n_queens(int n) {
    return place(n, 0, 0, 0, 0);
}
