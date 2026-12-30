#include "course_schedule_iv.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

void check_if_prerequisite(int n, int (*prerequisites)[2], int pre_count, int (*queries)[2], int query_count, bool *out) {
    bool (*reach)[n] = xcalloc((size_t)n, sizeof *reach);
    for (int i = 0; i < pre_count; i++) reach[prerequisites[i][0]][prerequisites[i][1]] = true;
    for (int k = 0; k < n; k++) { /* allow k as a stop in between */
        for (int a = 0; a < n; a++) {
            if (!reach[a][k]) continue;
            for (int b = 0; b < n; b++) reach[a][b] |= reach[k][b];
        }
    }
    for (int i = 0; i < query_count; i++) out[i] = reach[queries[i][0]][queries[i][1]];
    free(reach);
}
