#include "max_points_on_a_line.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"

static int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

int max_points(int (*points)[2], int n) {
    int best = 1;
    for (int i = 0; i < n; i++) {
        HashMap slopes = {0}; /* reduced direction -> number of points in it */
        for (int j = i + 1; j < n; j++) {
            int dx = points[j][0] - points[i][0], dy = points[j][1] - points[i][1];
            int g = gcd(abs(dx), abs(dy));
            dx /= g;
            dy /= g;
            if (dx < 0 || (dx == 0 && dy < 0)) { /* opposite directions are the same line */
                dx = -dx;
                dy = -dy;
            }
            long long count = ++*map_at(&slopes, dx * 1000003LL + dy);
            best = imax(best, 1 + (int)count);
        }
        map_free(&slopes);
    }
    return best;
}
