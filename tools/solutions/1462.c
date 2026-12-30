//// h
/*
 * Each pair {a, b} of the pre_count prerequisites means that course a must be taken before course b. Writes to out[i]
 * whether queries[i][0] must be taken, directly or indirectly, before queries[i][1].
 */
void check_if_prerequisite(int n, int (*prerequisites)[2], int pre_count, int (*queries)[2], int query_count, bool *out);
//// v1
static bool reaches(const Vec *later, int from, int to, bool *seen) {
    if (from == to) return true;
    seen[from] = true;
    for (int i = 0; i < later[from].len; i++) {
        int next = later[from].data[i];
        if (!seen[next] && reaches(later, next, to, seen)) return true;
    }
    return false;
}

void check_if_prerequisite(int n, int (*prerequisites)[2], int pre_count, int (*queries)[2], int query_count, bool *out) {
    Vec *later = xcalloc((size_t)n, sizeof *later);
    bool *seen = xmalloc((size_t)n * sizeof *seen);
    for (int i = 0; i < pre_count; i++) vec_push(&later[prerequisites[i][0]], prerequisites[i][1]);
    for (int i = 0; i < query_count; i++) {
        memset(seen, 0, (size_t)n * sizeof *seen);
        out[i] = reaches(later, queries[i][0], queries[i][1], seen);
    }
    for (int i = 0; i < n; i++) vec_free(&later[i]);
    free(later);
    free(seen);
}
//// v2
void check_if_prerequisite(int n, int (*prerequisites)[2], int pre_count, int (*queries)[2], int query_count, bool *out) {
    bool (*reach)[n] = xcalloc((size_t)n, sizeof *reach);
    for (int i = 0; i < pre_count; i++) reach[prerequisites[i][0]][prerequisites[i][1]] = true;
    for (int k = 0; k < n; k++) { /* allow k as a stop in between */
        for (int a = 0; a < n; a++) {
            if (!reach[a][k]) continue;
            for (int b = 0; b < n; b++) reach[a][b] |= reach[k][b];
        }
    }
    for (int i = 0; i < query_count; i++) out[i] = reach[queries[i][0]][queries[i][1]];
    free(reach);
}
//// test
TEST(examples) {
    bool out[2];
    check_if_prerequisite(2, ROWS(2, {1, 0}), ROWS(2, {0, 1}, {1, 0}), out);
    CHECK(!out[0] && out[1]);
    check_if_prerequisite(2, NULL, 0, ROWS(2, {1, 0}, {0, 1}), out);
    CHECK(!out[0] && !out[1]);
    check_if_prerequisite(3, ROWS(2, {1, 2}, {1, 0}, {2, 0}), ROWS(2, {1, 0}, {1, 2}), out);
    CHECK(out[0] && out[1]);
    check_if_prerequisite(4, ROWS(2, {0, 1}, {1, 2}, {2, 3}), ROWS(2, {0, 3}, {3, 0}), out);
    CHECK(out[0] && !out[1]);
}
