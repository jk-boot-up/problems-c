#include "flip_image.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

void flip_and_invert_image(int n, int image[n][n]) {
    int (*out)[n] = xmalloc((size_t)n * sizeof *out);
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) out[r][c] = 1 - image[r][n - 1 - c];
    }
    memcpy(image, out, (size_t)n * sizeof *out);
    free(out);
}
