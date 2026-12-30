#include "adjacent_same_color.h"

#include <stdlib.h>

#include "alloc.h"

void color_the_array(int n, int (*queries)[2], int count, int *out) {
    int *color = xcalloc((size_t)n, sizeof *color);
    for (int q = 0; q < count; q++) {
        color[queries[q][0]] = queries[q][1];
        out[q] = 0;
        for (int i = 1; i < n; i++) out[q] += color[i] != 0 && color[i] == color[i - 1];
    }
    free(color);
}
