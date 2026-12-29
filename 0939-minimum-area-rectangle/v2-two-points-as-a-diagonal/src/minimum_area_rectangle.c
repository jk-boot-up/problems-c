#include "minimum_area_rectangle.h"

#include <limits.h>
#include <stdlib.h>

#include "hash_map.h"

static long long key(int x, int y) { return x * 100000LL + y; }

int min_area_rect(int (*points)[2], int n) {
    HashMap set = {0};
    int best = INT_MAX;
    for (int i = 0; i < n; i++) map_add(&set, key(points[i][0], points[i][1]));
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            const int *a = points[i], *b = points[j];
            int area = abs(a[0] - b[0]) * abs(a[1] - b[1]);
            if (area == 0 || area >= best) continue;
            if (map_has(&set, key(a[0], b[1])) && map_has(&set, key(b[0], a[1]))) best = area;
        }
    }
    map_free(&set);
    return best == INT_MAX ? 0 : best;
}
