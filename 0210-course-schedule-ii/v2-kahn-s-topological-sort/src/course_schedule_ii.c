#include "course_schedule_ii.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

Vec find_order(int num_courses, int (*prerequisites)[2], int n) {
    Vec *next = xcalloc((size_t)num_courses, sizeof *next), order = {0};
    int *indegree = xcalloc((size_t)num_courses, sizeof *indegree);
    for (int i = 0; i < n; i++) {
        vec_push(&next[prerequisites[i][1]], prerequisites[i][0]);
        indegree[prerequisites[i][0]]++;
    }
    for (int c = 0; c < num_courses; c++) if (indegree[c] == 0) vec_push(&order, c);
    for (int taken = 0; taken < order.len; taken++) { /* order doubles as the queue */
        const Vec *after = &next[order.data[taken]];
        for (int i = 0; i < after->len; i++) {
            if (--indegree[after->data[i]] == 0) vec_push(&order, after->data[i]);
        }
    }
    if (order.len < num_courses) vec_free(&order);
    for (int c = 0; c < num_courses; c++) vec_free(&next[c]);
    free(next);
    free(indegree);
    return order;
}
