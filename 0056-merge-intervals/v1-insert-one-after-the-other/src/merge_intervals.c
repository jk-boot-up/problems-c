#include "merge_intervals.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

/* Adds [start, end] to the sorted, disjoint list. */
static Vec2 insert(Vec2 *list, int start, int end) {
    Vec2 out = {0};
    int i = 0;
    while (i < list->len && list->data[i].data[1] < start) vec2_push(&out, list->data[i++]);
    for (; i < list->len && list->data[i].data[0] <= end; i++) {
        start = imin(start, list->data[i].data[0]);
        end = imax(end, list->data[i].data[1]);
        vec_free(&list->data[i]);
    }
    vec2_push(&out, vec_copy((int[]){start, end}, 2));
    while (i < list->len) vec2_push(&out, list->data[i++]);
    free(list->data); /* its rows have moved to out */
    return out;
}

Vec2 merge(int (*intervals)[2], int n) {
    Vec2 merged = {0};
    for (int i = 0; i < n; i++) merged = insert(&merged, intervals[i][0], intervals[i][1]);
    return merged;
}
