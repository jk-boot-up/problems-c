#include "visit_all_points.h"

#include <stdlib.h>

#include "util.h"

int min_time_to_visit_all_points(int (*points)[2], int n) {
    int time = 0;
    for (int i = 1; i < n; i++) time += imax(abs(points[i][0] - points[i - 1][0]), abs(points[i][1] - points[i - 1][1]));
    return time;
}
