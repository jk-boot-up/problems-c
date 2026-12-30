#include "rotate_image.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

void rotate(int n, int matrix[n][n]) {
    int (*rotated)[n] = xmalloc((size_t)n * sizeof *rotated);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            rotated[j][n - 1 - i] = matrix[i][j];
        }
    }
    memcpy(matrix, rotated, (size_t)n * sizeof *rotated);
    free(rotated);
}
