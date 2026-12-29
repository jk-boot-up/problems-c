#include "bus_routes.h"

#include <stdbool.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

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
