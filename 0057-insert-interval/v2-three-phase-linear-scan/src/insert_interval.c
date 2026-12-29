#include "insert_interval.h"

#include "util.h"
#include "vec.h"

Vec2 insert(int (*intervals)[2], int n, int start, int end) {
    Vec2 out = {0};
    int i = 0;
    while (i < n && intervals[i][1] < start) vec2_push(&out, vec_copy(intervals[i++], 2));
    while (i < n && intervals[i][0] <= end) {
        start = imin(start, intervals[i][0]);
        end = imax(end, intervals[i][1]);
        i++;
    }
    vec2_push(&out, vec_copy((int[]){start, end}, 2));
    while (i < n) vec2_push(&out, vec_copy(intervals[i++], 2));
    return out;
}
