#include "sort_people.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

void sort_people(char *const *names, const int *heights, int n, const char **out) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order); /* {-height, index} */
    for (int i = 0; i < n; i++) {
        order[i][0] = -heights[i];
        order[i][1] = i;
    }
    qsort(order, (size_t)n, sizeof *order, cmp_first);
    for (int i = 0; i < n; i++) out[i] = names[order[i][1]];
    free(order);
}
