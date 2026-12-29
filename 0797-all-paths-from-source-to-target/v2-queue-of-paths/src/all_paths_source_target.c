#include "all_paths_source_target.h"

#include "vec.h"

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
