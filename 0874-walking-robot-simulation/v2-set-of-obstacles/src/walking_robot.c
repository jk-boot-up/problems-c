#include "walking_robot.h"

#include "hash_map.h"
#include "util.h"

static long long key(int x, int y) { return x * 1000003LL + y; }

int robot_sim(const int *commands, int n, int (*obstacles)[2], int count) {
    static const int DX[] = {0, 1, 0, -1}, DY[] = {1, 0, -1, 0};
    HashMap blocked = {0};
    for (int i = 0; i < count; i++) map_add(&blocked, key(obstacles[i][0], obstacles[i][1]));
    int x = 0, y = 0, d = 0, best = 0;
    for (int i = 0; i < n; i++) {
        if (commands[i] == -1) d = (d + 1) % 4;
        if (commands[i] == -2) d = (d + 3) % 4;
        for (int steps = commands[i]; steps > 0 && !map_has(&blocked, key(x + DX[d], y + DY[d])); steps--) {
            x += DX[d];
            y += DY[d];
        }
        best = imax(best, x * x + y * y);
    }
    map_free(&blocked);
    return best;
}
