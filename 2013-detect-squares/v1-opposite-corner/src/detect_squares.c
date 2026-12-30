#include "detect_squares.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "vec.h"

struct DetectSquares {
    Vec points; /* x and y of each point as 1001 * x + y */
    HashMap at; /* the same number -> how often */
};

DetectSquares *detect_squares_create(void) { return xcalloc(1, sizeof(DetectSquares)); }

void detect_squares_add(DetectSquares *d, const int point[2]) {
    int key = 1001 * point[0] + point[1];
    vec_push(&d->points, key);
    ++*map_at(&d->at, key);
}

int detect_squares_count(const DetectSquares *d, const int point[2]) {
    long long total = 0;
    for (int i = 0; i < d->points.len; i++) {
        int x = d->points.data[i] / 1001, y = d->points.data[i] % 1001;
        if (x == point[0] || abs(x - point[0]) != abs(y - point[1])) continue;
        total += map_get(&d->at, 1001 * x + point[1], 0) * map_get(&d->at, 1001 * point[0] + y, 0);
    }
    return (int)total;
}

void detect_squares_free(DetectSquares *d) {
    vec_free(&d->points);
    map_free(&d->at);
    free(d);
}
