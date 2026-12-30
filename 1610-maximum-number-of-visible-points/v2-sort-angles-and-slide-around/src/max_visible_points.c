#include "max_visible_points.h"

#include <math.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static int cmp_double(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

int visible_points(int (*points)[2], int n, int angle, int x, int y) {
    const double pi = acos(-1);
    double *direction = xmalloc(2 * (size_t)n * sizeof *direction); /* in degrees, each one also plus 360 */
    int size = 0, best = 0;
    for (int i = 0; i < n; i++) {
        int dx = points[i][0] - x, dy = points[i][1] - y;
        if (dx != 0 || dy != 0) direction[size++] = atan2(dy, dx) * 180 / pi;
    }
    qsort(direction, (size_t)size, sizeof *direction, cmp_double);
    for (int i = 0; i < size; i++) direction[size + i] = direction[i] + 360;
    for (int from = 0, to = 0; from < size; from++) {
        while (to < 2 * size && direction[to] - direction[from] <= angle + 1e-9) to++;
        best = imax(best, to - from);
    }
    free(direction);
    return best + n - size;
}
