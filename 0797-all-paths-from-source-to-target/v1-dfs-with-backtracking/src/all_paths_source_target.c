#include "all_paths_source_target.h"

#include "vec.h"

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
