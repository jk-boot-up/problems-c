#include "course_schedule.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static int cmp_deadline(const void *a, const void *b) { return cmp_int((const int *)a + 1, (const int *)b + 1); }

int schedule_course(int (*courses)[2], int n) {
    int (*by_deadline)[2] = xmalloc((size_t)n * sizeof *by_deadline), most = 0;
    int *finish = xcalloc((size_t)n + 1, sizeof *finish); /* shortest time for each number of courses */
    memcpy(by_deadline, courses, (size_t)n * sizeof *by_deadline);
    qsort(by_deadline, (size_t)n, sizeof *by_deadline, cmp_deadline);
    for (int i = 0; i < n; i++) {
        for (int k = most; k >= 0; k--) {
            int end = finish[k] + by_deadline[i][0];
            if (end > by_deadline[i][1]) continue;
            if (k == most) finish[++most] = end;
            else finish[k + 1] = imin(finish[k + 1], end);
        }
    }
    free(by_deadline);
    free(finish);
    return most;
}
