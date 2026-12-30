#include "maximum_units_on_truck.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static int most_units_first(const void *a, const void *b) {
    return cmp_int((const int *)b + 1, (const int *)a + 1);
}

int maximum_units(int (*types)[2], int n, int truck_size) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted), units = 0;
    memcpy(sorted, types, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, most_units_first);
    for (int i = 0; i < n; i++) {
        int boxes = imin(sorted[i][0], truck_size);
        units += boxes * sorted[i][1];
        truck_size -= boxes;
    }
    free(sorted);
    return units;
}
