//// h
/*
 * prerequisites[i] = {a, b}: course b must be taken before a. Returns an order in which all courses can be taken, or an
 * empty one if there is none. The caller frees it.
 */
Vec find_order(int num_courses, int (*prerequisites)[2], int n);
//// v1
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
//// v2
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
//// test
TEST(diamond) {
    int pre[][2] = {{1, 0}, {2, 0}, {3, 1}, {3, 2}}, pos[4] = {0};
    Vec order = find_order(4, pre, 4);
    CHECK_INT(4, order.len);
    for (int i = 0; i < order.len; i++) pos[order.data[i]] = i;
    for (int i = 0; i < 4; i++) CHECK(pos[pre[i][1]] < pos[pre[i][0]]);
    vec_free(&order);
}

TEST(cycle) {
    CHECK_VEC("[]", find_order(2, ROWS(2, {1, 0}, {0, 1})));
}

TEST(single) {
    CHECK_VEC("[0]", find_order(1, NULL, 0));
}
