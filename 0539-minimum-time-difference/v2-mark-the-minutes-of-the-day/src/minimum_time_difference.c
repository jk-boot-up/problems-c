#include "minimum_time_difference.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

int find_min_difference(char *const *time_points, int n) {
    bool marked[1440] = {false};
    for (int i = 0; i < n; i++) {
        int minute = 60 * atoi(time_points[i]) + atoi(time_points[i] + 3);
        if (marked[minute]) return 0;
        marked[minute] = true;
    }
    int first = -1, last = -1, best = 1440;
    for (int minute = 0; minute < 1440; minute++) {
        if (!marked[minute]) continue;
        if (first < 0) first = minute;
        else best = imin(best, minute - last);
        last = minute;
    }
    return imin(best, first + 1440 - last);
}
