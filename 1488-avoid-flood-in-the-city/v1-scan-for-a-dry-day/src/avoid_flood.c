#include "avoid_flood.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"

bool avoid_flood(const int *rains, int n, int *out) {
    HashMap last_rain = {0};
    bool possible = true;
    memset(out, 0, (size_t)n * sizeof *out);
    for (int day = 0; day < n && possible; day++) {
        int lake = rains[day];
        if (lake == 0) continue;
        out[day] = -1;
        int dry = (int)map_get(&last_rain, lake, -1);
        map_put(&last_rain, lake, day);
        if (dry < 0) continue;
        while (dry < day && out[dry] != 0) dry++;
        possible = dry < day;
        if (possible) out[dry] = lake;
    }
    for (int i = 0; i < n; i++) {
        if (out[i] == 0) out[i] = 1;
    }
    map_free(&last_rain);
    return possible;
}
