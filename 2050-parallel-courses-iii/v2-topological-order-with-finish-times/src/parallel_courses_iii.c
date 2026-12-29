#include "parallel_courses_iii.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

int minimum_time(int n, int (*relations)[2], int count, const int *time) {
    size_t size = (size_t)n;
    Vec *next = calloc(size, sizeof *next);
    int *waiting = calloc(size, sizeof *waiting), *start = calloc(size, sizeof *start);
    int *ready = malloc(size * sizeof *ready), head = 0, tail = 0, months = 0;
    for (int i = 0; i < count; i++) {
        vec_push(&next[relations[i][0] - 1], relations[i][1] - 1);
        waiting[relations[i][1] - 1]++;
    }
    for (int i = 0; i < n; i++) {
        if (waiting[i] == 0) ready[tail++] = i;
    }
    while (head < tail) {
        int c = ready[head++], end = start[c] + time[c];
        months = imax(months, end);
        for (int i = 0; i < next[c].len; i++) {
            int d = next[c].data[i];
            start[d] = imax(start[d], end);
            if (--waiting[d] == 0) ready[tail++] = d;
        }
    }
    for (int i = 0; i < n; i++) vec_free(&next[i]);
    free(next);
    free(waiting);
    free(start);
    free(ready);
    return months;
}
