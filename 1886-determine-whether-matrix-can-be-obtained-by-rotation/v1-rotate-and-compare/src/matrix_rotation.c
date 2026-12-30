#include "matrix_rotation.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool find_rotation(int n, int mat[n][n], int target[n][n]) {
    size_t size = (size_t)n * sizeof *mat;
    int (*now)[n] = xmalloc(size), (*rotated)[n] = xmalloc(size);
    memcpy(now, mat, size);
    bool found = memcmp(now, target, size) == 0;
    for (int turn = 0; turn < 3 && !found; turn++) {
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) rotated[c][n - 1 - r] = now[r][c];
        }
        memcpy(now, rotated, size);
        found = memcmp(now, target, size) == 0;
    }
    free(now);
    free(rotated);
    return found;
}
