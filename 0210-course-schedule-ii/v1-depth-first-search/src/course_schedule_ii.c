#include "course_schedule_ii.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

enum { NEW, IN_PROGRESS, DONE };

/* Takes everything the course needs, then the course. Returns false on a cycle. */
static bool finish(const Vec *needs, int *state, int course, Vec *order) {
    if (state[course] != NEW) return state[course] == DONE;
    state[course] = IN_PROGRESS;
    for (int i = 0; i < needs[course].len; i++) {
        if (!finish(needs, state, needs[course].data[i], order)) return false;
    }
    state[course] = DONE;
    vec_push(order, course);
    return true;
}

Vec find_order(int num_courses, int (*prerequisites)[2], int n) {
    Vec *needs = xcalloc((size_t)num_courses, sizeof *needs), order = {0};
    for (int i = 0; i < n; i++) vec_push(&needs[prerequisites[i][0]], prerequisites[i][1]);
    int *state = xcalloc((size_t)num_courses, sizeof *state);
    bool ok = true;
    for (int c = 0; c < num_courses && ok; c++) ok = finish(needs, state, c, &order);
    if (!ok) vec_free(&order);
    for (int c = 0; c < num_courses; c++) vec_free(&needs[c]);
    free(needs);
    free(state);
    return order;
}
