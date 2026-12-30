//// h
/* prerequisites[i] = {a, b}: course b must be taken before a. Returns whether all courses can be taken. */
bool can_finish(int num_courses, int (*prerequisites)[2], int n);
//// v1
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
//// v2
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
//// test
TEST(possible) {
    CHECK(can_finish(2, ROWS(2, {1, 0})));
    CHECK(can_finish(4, ROWS(2, {1, 0}, {2, 0}, {3, 1}, {3, 2})));
}

TEST(cycle) {
    CHECK(!can_finish(2, ROWS(2, {1, 0}, {0, 1})));
    CHECK(!can_finish(3, ROWS(2, {0, 1}, {1, 2}, {2, 0})));
}

TEST(no_prerequisites) {
    CHECK(can_finish(3, NULL, 0));
}
