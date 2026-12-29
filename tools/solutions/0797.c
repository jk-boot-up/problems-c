//// h
/* graph[i] lists the nodes that follow node i; there are no cycles. Returns all paths from node 0 to node n - 1. */
Vec2 all_paths_source_target(const Vec *graph, int n);
//// v1
static void dfs(const Vec *graph, int n, int u, Vec *path, Vec2 *out) {
    if (u == n - 1) {
        vec2_push(out, vec_copy(path->data, path->len));
        return;
    }
    for (int i = 0; i < graph[u].len; i++) {
        vec_push(path, graph[u].data[i]);
        dfs(graph, n, graph[u].data[i], path, out);
        vec_pop(path);
    }
}

Vec2 all_paths_source_target(const Vec *graph, int n) {
    Vec2 out = {0};
    Vec path = {0};
    vec_push(&path, 0);
    dfs(graph, n, 0, &path, &out);
    vec_free(&path);
    return out;
}
//// v2
Vec2 all_paths_source_target(const Vec *graph, int n) {
    Vec2 out = {0}, queue = {0};
    Vec first = {0};
    vec_push(&first, 0);
    vec2_push(&queue, first);
    for (int head = 0; head < queue.len; head++) {
        Vec path = queue.data[head];
        int last = vec_top(&path);
        for (int i = 0; i < graph[last].len; i++) {
            Vec longer = vec_copy(path.data, path.len);
            vec_push(&longer, graph[last].data[i]);
            vec2_push(&queue, longer);
        }
        if (last == n - 1) vec2_push(&out, vec_copy(path.data, path.len));
    }
    vec2_free(&queue);
    return out;
}
//// test
#define TO(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {TO(1, 2), TO(3), TO(3), {0}};
    CHECK_VEC2("[[0,1,3],[0,2,3]]", all_paths_source_target(one, 4));
    Vec two[] = {TO(4, 3, 1), TO(3, 2, 4), TO(3), TO(4), {0}};
    CHECK_VEC2_ANY("[[0,1,2,3,4],[0,1,3,4],[0,1,4],[0,3,4],[0,4]]", all_paths_source_target(two, 5));
}
