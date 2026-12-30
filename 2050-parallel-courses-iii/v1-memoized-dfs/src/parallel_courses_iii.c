#include "parallel_courses_iii.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

/* Returns when course c ends; finish holds the known results. */
static int finish_of(const Vec *needs, const int *time, int *finish, int c) {
    if (finish[c] > 0) return finish[c];
    int start = 0;
    for (int i = 0; i < needs[c].len; i++) start = imax(start, finish_of(needs, time, finish, needs[c].data[i]));
    return finish[c] = start + time[c];
}

int minimum_time(int n, int (*relations)[2], int count, const int *time) {
    Vec *needs = xcalloc((size_t)n, sizeof *needs);
    int *finish = xcalloc((size_t)n, sizeof *finish), months = 0;
    for (int i = 0; i < count; i++) vec_push(&needs[relations[i][1] - 1], relations[i][0] - 1);
    for (int i = 0; i < n; i++) months = imax(months, finish_of(needs, time, finish, i));
    for (int i = 0; i < n; i++) vec_free(&needs[i]);
    free(needs);
    free(finish);
    return months;
}
