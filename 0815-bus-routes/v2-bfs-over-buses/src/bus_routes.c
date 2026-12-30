#include "bus_routes.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "vec.h"

int num_buses_to_destination(const Vec *routes, int n, int source, int target) {
    if (source == target) return 0;
    HashMap index_of = {0}, seen = {0}; /* index_of: stop -> index of its buses */
    Vec2 buses_at = {0};
    Vec queue = {0};
    for (int b = 0; b < n; b++) {
        for (int i = 0; i < routes[b].len; i++) {
            int stop = routes[b].data[i];
            if (!map_has(&index_of, stop)) {
                map_put(&index_of, stop, buses_at.len);
                vec2_push(&buses_at, (Vec){0});
            }
            vec_push(&buses_at.data[map_get(&index_of, stop, 0)], b);
        }
    }
    bool *used = xcalloc((size_t)n + 1, sizeof *used);
    int result = -1;
    if (map_has(&index_of, source)) vec_push(&queue, source);
    map_add(&seen, source);
    for (int head = 0, count = 1; head < queue.len && result < 0; count++) {
        for (int level_end = queue.len; head < level_end; head++) {
            const Vec *buses = &buses_at.data[map_get(&index_of, queue.data[head], 0)];
            for (int i = 0; i < buses->len; i++) {
                int b = buses->data[i];
                if (used[b]) continue;
                used[b] = true;
                for (int k = 0; k < routes[b].len; k++) {
                    int stop = routes[b].data[k];
                    if (stop == target) result = count;
                    if (map_add(&seen, stop)) vec_push(&queue, stop);
                }
            }
        }
    }
    map_free(&index_of);
    map_free(&seen);
    vec2_free(&buses_at);
    vec_free(&queue);
    free(used);
    return result;
}
