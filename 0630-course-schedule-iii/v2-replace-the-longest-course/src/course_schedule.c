#include "course_schedule.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

static int cmp_deadline(const void *a, const void *b) { return cmp_int((const int *)a + 1, (const int *)b + 1); }

int schedule_course(int (*courses)[2], int n) {
    int (*by_deadline)[2] = xmalloc((size_t)n * sizeof *by_deadline);
    memcpy(by_deadline, courses, (size_t)n * sizeof *by_deadline);
    qsort(by_deadline, (size_t)n, sizeof *by_deadline, cmp_deadline);
    Heap taken = {0}; /* negative durations, so that the longest is on top */
    long long time = 0;
    for (int i = 0; i < n; i++) {
        heap_push(&taken, -by_deadline[i][0], 0, 0);
        time += by_deadline[i][0];
        if (time > by_deadline[i][1]) time += heap_pop(&taken).key;
    }
    int count = taken.len;
    heap_free(&taken);
    free(by_deadline);
    return count;
}
