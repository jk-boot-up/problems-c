#include "interval_intersections.h"

#include "util.h"
#include "vec.h"

Vec2 interval_intersection(int (*first_list)[2], int m, int (*second_list)[2], int n) {
    Vec2 out = {0};
    for (int i = 0, j = 0; i < m && j < n;) {
        int start = imax(first_list[i][0], second_list[j][0]), end = imin(first_list[i][1], second_list[j][1]);
        if (start <= end) vec2_push(&out, vec_copy((int[]){start, end}, 2));
        if (first_list[i][1] < second_list[j][1]) i++; else j++;
    }
    return out;
}
