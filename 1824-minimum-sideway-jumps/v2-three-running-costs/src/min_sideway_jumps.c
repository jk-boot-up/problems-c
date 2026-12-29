#include "min_sideway_jumps.h"

#include "util.h"

int min_side_jumps(const int *obstacles, int n) {
    int cost[] = {1, 0, 1}; /* jumps to be in each lane at the current point */
    for (int i = 0; i < n; i++) {
        int blocked = obstacles[i] - 1;
        if (blocked >= 0) cost[blocked] = 1000000;
        int jump = imin(cost[0], imin(cost[1], cost[2])) + 1;
        for (int lane = 0; lane < 3; lane++) {
            if (lane != blocked) cost[lane] = imin(cost[lane], jump);
        }
    }
    return imin(cost[0], imin(cost[1], cost[2]));
}
