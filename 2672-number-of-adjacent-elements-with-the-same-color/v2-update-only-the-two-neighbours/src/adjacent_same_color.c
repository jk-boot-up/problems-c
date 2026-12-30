#include "adjacent_same_color.h"

#include <stdlib.h>

#include "alloc.h"

/* Returns how many of the two neighbours have the color of element i. */
static int matches(const int *color, int i) {
    return color[i] == 0 ? 0 : (color[i - 1] == color[i]) + (color[i + 1] == color[i]);
}

void color_the_array(int n, int (*queries)[2], int count, int *out) {
    int *color = xcalloc((size_t)n + 2, sizeof *color), same = 0; /* a 0 on both sides */
    for (int q = 0; q < count; q++) {
        int i = queries[q][0] + 1;
        same -= matches(color, i);
        color[i] = queries[q][1];
        same += matches(color, i);
        out[q] = same;
    }
    free(color);
}
