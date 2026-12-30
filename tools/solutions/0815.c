//// h
/* Bus i goes round and round between the stops routes[i]. Returns the fewest buses from source to target, or -1. */
int num_buses_to_destination(const Vec *routes, int n, int source, int target);
//// v1
int num_buses_to_destination(const Vec *routes, int n, int source, int target) {
    int far = n + 1;
    HashMap cost = {0}; /* stop -> fewest buses so far */
    map_put(&cost, source, 0);
    for (bool changed = true; changed;) {
        changed = false;
        for (int b = 0; b < n; b++) {
            int best = far;
            for (int i = 0; i < routes[b].len; i++) best = imin(best, (int)map_get(&cost, routes[b].data[i], far));
            for (int i = 0; i < routes[b].len; i++) {
                if (best + 1 >= map_get(&cost, routes[b].data[i], far)) continue;
                map_put(&cost, routes[b].data[i], best + 1);
                changed = true;
            }
        }
    }
    int result = (int)map_get(&cost, target, -1);
    map_free(&cost);
    return result;
}
//// v2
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
//// test
#define STOPS(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {STOPS(1, 2, 7), STOPS(3, 6, 7)}, two[] = {STOPS(7, 12), STOPS(4, 5, 15), STOPS(6), STOPS(15, 19), STOPS(9, 12, 13)};
    Vec three[] = {STOPS(1, 2)}, four[] = {STOPS(1, 2), STOPS(2, 3), STOPS(3, 4)};
    CHECK_INT(2, num_buses_to_destination(one, 2, 1, 6));
    CHECK_INT(-1, num_buses_to_destination(two, 5, 15, 12));
    CHECK_INT(0, num_buses_to_destination(three, 1, 5, 5));
    CHECK_INT(3, num_buses_to_destination(four, 3, 1, 4));
    CHECK_INT(-1, num_buses_to_destination(four, 3, 9, 4));
}
