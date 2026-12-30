#include "maximum_building_height.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int max_building(int n, int (*restrictions)[2], int count) {
    int r = count + 1, (*limits)[2] = xmalloc((size_t)r * sizeof *limits);
    limits[0][0] = 1;
    limits[0][1] = 0;
    if (count > 0) memcpy(limits + 1, restrictions, (size_t)count * sizeof *limits);
    qsort(limits, (size_t)r, sizeof *limits, cmp_first);
    int best = 0, last = 1, last_height = 0;
    for (int i = 0; i < r; i++) {
        int id = limits[i][0], height = limits[i][1];
        for (int j = 0; j < r; j++) height = imin(height, limits[j][1] + abs(id - limits[j][0]));
        best = imax(best, (height + last_height + id - last) / 2);
        last = id;
        last_height = height;
    }
    free(limits);
    return imax(best, last_height + n - last);
}
