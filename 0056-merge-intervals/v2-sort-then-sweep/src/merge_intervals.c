#include "merge_intervals.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

Vec2 merge(int (*intervals)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, intervals, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_first);
    Vec2 out = {0};
    for (int i = 0; i < n; i++) {
        int *last_end = out.len > 0 ? &out.data[out.len - 1].data[1] : NULL;
        if (last_end && sorted[i][0] <= *last_end) {
            *last_end = imax(*last_end, sorted[i][1]);
        } else {
            vec2_push(&out, vec_copy(sorted[i], 2));
        }
    }
    free(sorted);
    return out;
}
