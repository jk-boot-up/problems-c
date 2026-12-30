#include "skyline.h"

#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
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
    Heap heap = {0}; /* the highest building on top, together with its right end */
    int next = 0;
    for (int k = 0; k < 2 * n; k++) {
        int x = xs[k];
        for (; next < n && buildings[next][0] <= x; next++) heap_push(&heap, -buildings[next][2], 0, buildings[next][1]);
        while (heap.len > 0 && heap_top(&heap).value <= x) heap_pop(&heap);
        int height = heap.len == 0 ? 0 : (int)-heap_top(&heap).key;
        if (out.len == 0 || out.data[out.len - 1].data[1] != height) vec2_push(&out, vec_copy((int[]){x, height}, 2));
    }
    heap_free(&heap);
    free(xs);
    return out;
}
