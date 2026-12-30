#include "course_schedule_iv.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

static bool reaches(const Vec *later, int from, int to, bool *seen) {
    if (from == to) return true;
    seen[from] = true;
    for (int i = 0; i < later[from].len; i++) {
        int next = later[from].data[i];
        if (!seen[next] && reaches(later, next, to, seen)) return true;
    }
    return false;
}

void check_if_prerequisite(int n, int (*prerequisites)[2], int pre_count, int (*queries)[2], int query_count, bool *out) {
    Vec *later = xcalloc((size_t)n, sizeof *later);
    bool *seen = xmalloc((size_t)n * sizeof *seen);
    for (int i = 0; i < pre_count; i++) vec_push(&later[prerequisites[i][0]], prerequisites[i][1]);
    for (int i = 0; i < query_count; i++) {
        memset(seen, 0, (size_t)n * sizeof *seen);
        out[i] = reaches(later, queries[i][0], queries[i][1], seen);
    }
    for (int i = 0; i < n; i++) vec_free(&later[i]);
    free(later);
    free(seen);
}
