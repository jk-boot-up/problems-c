#include "k_closest_points.h"

#include <stdlib.h>

#include "vec.h"

static int by_distance(const void *a, const void *b) {
    const int *p = a, *q = b;
    int x = p[0] * p[0] + p[1] * p[1], y = q[0] * q[0] + q[1] * q[1];
    return (x > y) - (x < y);
}

Vec2 k_closest(int (*points)[2], int n, int k) {
    qsort(points, (size_t)n, sizeof *points, by_distance);
    Vec2 out = {0};
    for (int i = 0; i < k; i++) vec2_push(&out, vec_copy(points[i], 2));
    return out;
}
