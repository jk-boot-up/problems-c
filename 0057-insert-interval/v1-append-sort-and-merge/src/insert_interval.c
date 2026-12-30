#include "insert_interval.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

Vec2 insert(int (*intervals)[2], int n, int start, int end) {
    int (*all)[2] = xmalloc((size_t)(n + 1) * sizeof *all);
    if (n > 0) memcpy(all, intervals, (size_t)n * sizeof *all);
    all[n][0] = start;
    all[n][1] = end;
    qsort(all, (size_t)n + 1, sizeof *all, cmp_first);
    Vec2 out = {0};
    for (int i = 0; i <= n; i++) {
        int *last_end = out.len > 0 ? &out.data[out.len - 1].data[1] : NULL;
        if (last_end && *last_end >= all[i][0]) *last_end = imax(*last_end, all[i][1]);
        else vec2_push(&out, vec_copy(all[i], 2));
    }
    free(all);
    return out;
}
