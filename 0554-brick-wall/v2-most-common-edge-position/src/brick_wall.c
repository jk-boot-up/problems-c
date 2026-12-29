#include "brick_wall.h"

#include "hash_map.h"
#include "util.h"
#include "vec.h"

int least_bricks(const Vec *wall, int n) {
    HashMap edges = {0}; /* rows with an edge at each position */
    int most = 0;
    for (int r = 0; r < n; r++) {
        int at = 0;
        for (int i = 0; i < wall[r].len - 1; i++) {
            at += wall[r].data[i];
            most = imax(most, (int)++*map_at(&edges, at));
        }
    }
    map_free(&edges);
    return n - most;
}
