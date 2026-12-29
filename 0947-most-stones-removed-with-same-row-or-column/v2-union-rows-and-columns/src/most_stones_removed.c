#include "most_stones_removed.h"

#include "hash_map.h"

static long long find(HashMap *parent, long long x, int *groups) {
    if (!map_has(parent, x)) {
        map_put(parent, x, x);
        ++*groups;
    }
    for (long long above; (above = map_get(parent, x, x)) != x; x = above) {
        map_put(parent, x, map_get(parent, above, above)); /* shortens the way for later calls */
    }
    return x;
}

int remove_stones(int (*stones)[2], int n) {
    HashMap parent = {0};
    int groups = 0;
    for (int i = 0; i < n; i++) {
        long long row = find(&parent, stones[i][0], &groups);
        long long column = find(&parent, ~stones[i][1], &groups); /* negative, so never equal to a row */
        if (row == column) continue;
        map_put(&parent, row, column);
        groups--;
    }
    map_free(&parent);
    return n - groups;
}
