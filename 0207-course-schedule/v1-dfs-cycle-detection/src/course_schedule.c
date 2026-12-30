#include "course_schedule.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

enum { UNVISITED, ON_PATH, DONE };

static bool has_cycle(const Vec *next, int *state, int c) {
    if (state[c] == ON_PATH) return true;
    if (state[c] == DONE) return false;
    state[c] = ON_PATH;
    for (int i = 0; i < next[c].len; i++) {
        if (has_cycle(next, state, next[c].data[i])) return true;
    }
    state[c] = DONE;
    return false;
}

bool can_finish(int num_courses, int (*prerequisites)[2], int n) {
    Vec *next = xcalloc((size_t)num_courses, sizeof *next);
    for (int i = 0; i < n; i++) vec_push(&next[prerequisites[i][1]], prerequisites[i][0]);
    int *state = xcalloc((size_t)num_courses, sizeof *state);
    bool ok = true;
    for (int c = 0; c < num_courses && ok; c++) ok = !has_cycle(next, state, c);
    for (int c = 0; c < num_courses; c++) vec_free(&next[c]);
    free(next);
    free(state);
    return ok;
}
