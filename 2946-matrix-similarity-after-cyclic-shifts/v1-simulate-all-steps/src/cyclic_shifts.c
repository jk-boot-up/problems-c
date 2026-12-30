#include "cyclic_shifts.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool are_similar(int m, int n, int mat[m][n], int k) {
    int *row = xmalloc((size_t)n * sizeof *row);
    size_t size = (size_t)n * sizeof *row, moved = size - sizeof *row; /* bytes of the row, and without one number */
    bool similar = true;
    for (int r = 0; r < m && similar; r++) {
        memcpy(row, mat[r], size);
        for (int step = 0; step < k; step++) {
            if (r % 2 == 0) {
                int first = row[0];
                memmove(row, row + 1, moved);
                row[n - 1] = first;
            } else {
                int last = row[n - 1];
                memmove(row + 1, row, moved);
                row[0] = last;
            }
        }
        similar = memcmp(row, mat[r], size) == 0;
    }
    free(row);
    return similar;
}
