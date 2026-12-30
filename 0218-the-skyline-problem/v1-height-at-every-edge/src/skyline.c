#include "skyline.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

Vec2 get_skyline(int (*buildings)[3], int n) {
    int *xs = xmalloc((size_t)(2 * n) * sizeof *xs);
    for (int i = 0; i < n; i++) {
        xs[2 * i] = buildings[i][0];
        xs[2 * i + 1] = buildings[i][1];
    }
    sort_ints(xs, 2 * n);
    Vec2 out = {0};
    for (int k = 0; k < 2 * n; k++) {
        int x = xs[k], height = 0;
        for (int i = 0; i < n; i++) {
            if (buildings[i][0] <= x && x < buildings[i][1]) height = imax(height, buildings[i][2]);
        }
        if (out.len == 0 || out.data[out.len - 1].data[1] != height) vec2_push(&out, vec_copy((int[]){x, height}, 2));
    }
    free(xs);
    return out;
}
