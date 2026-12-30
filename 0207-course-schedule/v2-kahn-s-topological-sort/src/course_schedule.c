#include "course_schedule.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

bool can_finish(int num_courses, int (*prerequisites)[2], int n) {
    Vec *next = xcalloc((size_t)num_courses, sizeof *next);
    int *indegree = xcalloc((size_t)num_courses, sizeof *indegree);
    for (int i = 0; i < n; i++) {
        vec_push(&next[prerequisites[i][1]], prerequisites[i][0]);
        indegree[prerequisites[i][0]]++;
    }
    int *queue = xmalloc((size_t)num_courses * sizeof *queue), taken = 0, tail = 0;
    for (int c = 0; c < num_courses; c++) if (indegree[c] == 0) queue[tail++] = c;
    while (taken < tail) {
        const Vec *after = &next[queue[taken++]];
        for (int i = 0; i < after->len; i++) {
            if (--indegree[after->data[i]] == 0) queue[tail++] = after->data[i];
        }
    }
    for (int c = 0; c < num_courses; c++) vec_free(&next[c]);
    free(next);
    free(indegree);
    free(queue);
    return taken == num_courses;
}
