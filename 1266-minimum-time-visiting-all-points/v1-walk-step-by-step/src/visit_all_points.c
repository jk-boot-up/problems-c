#include "visit_all_points.h"

#include "util.h"

int min_time_to_visit_all_points(int (*points)[2], int n) {
    int x = points[0][0], y = points[0][1], time = 0;
    for (int i = 1; i < n; i++) {
        for (; x != points[i][0] || y != points[i][1]; time++) {
            x += cmp_int(&points[i][0], &x); /* 1, 0 or -1 */
            y += cmp_int(&points[i][1], &y);
        }
    }
    return time;
}
