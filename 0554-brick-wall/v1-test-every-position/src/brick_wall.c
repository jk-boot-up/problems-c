#include "brick_wall.h"

#include "util.h"
#include "vec.h"

static int crossed(const Vec *wall, int n, int position) {
    int count = 0;
    for (int r = 0; r < n; r++) {
        int at = 0;
        for (int i = 0; at < position; i++) at += wall[r].data[i];
        count += at != position;
    }
    return count;
}

int least_bricks(const Vec *wall, int n) {
    int best = n;
    for (int r = 0; r < n; r++) {
        int at = 0;
        for (int i = 0; i < wall[r].len - 1; i++) {
            at += wall[r].data[i];
            best = imin(best, crossed(wall, n, at));
        }
    }
    return best;
}
