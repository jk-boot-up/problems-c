//// h
/* Only room 0 is open; rooms[i] lists the rooms whose keys lie in room i. Returns whether all n rooms can be opened. */
bool can_visit_all_rooms(const Vec *rooms, int n);
//// v1
bool can_visit_all_rooms(const Vec *rooms, int n) {
    bool *open = xcalloc((size_t)n, sizeof *open);
    open[0] = true;
    int count = 1, before = 0;
    while (count > before) {
        before = count;
        for (int room = 0; room < n; room++) {
            if (!open[room]) continue;
            for (int i = 0; i < rooms[room].len; i++) {
                int key = rooms[room].data[i];
                if (!open[key]) count++;
                open[key] = true;
            }
        }
    }
    free(open);
    return count == n;
}
//// v2
bool can_visit_all_rooms(const Vec *rooms, int n) {
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int *stack = xmalloc((size_t)n * sizeof *stack), size = 0, visited = 1;
    seen[0] = true;
    stack[size++] = 0;
    while (size > 0) {
        const Vec *keys = &rooms[stack[--size]];
        for (int i = 0; i < keys->len; i++) {
            int key = keys->data[i];
            if (seen[key]) continue;
            seen[key] = true;
            visited++;
            stack[size++] = key;
        }
    }
    free(seen);
    free(stack);
    return visited == n;
}
//// test
#define KEYS(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {KEYS(1), KEYS(2), KEYS(3), {0}};
    CHECK(can_visit_all_rooms(one, 4));
    Vec two[] = {KEYS(1, 3), KEYS(3, 0, 1), KEYS(2), KEYS(0)};
    CHECK(!can_visit_all_rooms(two, 4));
}
