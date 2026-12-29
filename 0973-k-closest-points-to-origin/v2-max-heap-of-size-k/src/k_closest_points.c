#include "k_closest_points.h"

#include "heap.h"
#include "vec.h"

Vec2 k_closest(int (*points)[2], int n, int k) {
    Heap heap = {0}; /* negated distance -> index, so the farthest of the k points is on top */
    for (int i = 0; i < n; i++) {
        heap_push(&heap, -(points[i][0] * points[i][0] + points[i][1] * points[i][1]), 0, i);
        if (heap.len > k) heap_pop(&heap);
    }
    Vec2 out = {0};
    while (heap.len > 0) vec2_push(&out, vec_copy(points[heap_pop(&heap).value], 2));
    heap_free(&heap);
    return out;
}
