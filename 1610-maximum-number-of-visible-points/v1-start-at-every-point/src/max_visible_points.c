#include "max_visible_points.h"

#include <math.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int visible_points(int (*points)[2], int n, int angle, int x, int y) {
    const double pi = acos(-1);
    double *direction = xmalloc((size_t)n * sizeof *direction); /* in degrees */
    int size = 0, best = 0;
    for (int i = 0; i < n; i++) {
        int dx = points[i][0] - x, dy = points[i][1] - y;
        if (dx != 0 || dy != 0) direction[size++] = atan2(dy, dx) * 180 / pi;
    }
    for (int from = 0; from < size; from++) {
        int count = 0;
        for (int i = 0; i < size; i++) count += fmod(direction[i] - direction[from] + 360, 360) <= angle + 1e-9;
        best = imax(best, count);
    }
    free(direction);
    return best + n - size;
}
