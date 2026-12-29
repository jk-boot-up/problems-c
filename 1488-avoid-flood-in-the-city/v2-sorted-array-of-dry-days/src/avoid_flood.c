#include "avoid_flood.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "vec.h"

bool avoid_flood(const int *rains, int n, int *out) {
    HashMap last_rain = {0};
    Vec dry_days = {0}; /* the unused ones in ascending order */
    bool possible = true;
    for (int day = 0; day < n && possible; day++) {
        int lake = rains[day];
        out[day] = lake == 0 ? 1 : -1;
        if (lake == 0) {
            vec_push(&dry_days, day);
            continue;
        }
        int last = (int)map_get(&last_rain, lake, -1);
        map_put(&last_rain, lake, day);
        if (last < 0) continue;
        int lo = 0, hi = dry_days.len; /* search the first dry day after the last rain */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (dry_days.data[mid] < last) lo = mid + 1; else hi = mid;
        }
        possible = lo < dry_days.len;
        if (!possible) continue;
        out[dry_days.data[lo]] = lake;
        memmove(dry_days.data + lo, dry_days.data + lo + 1, (size_t)(--dry_days.len - lo) * sizeof(int));
    }
    map_free(&last_rain);
    vec_free(&dry_days);
    return possible;
}
