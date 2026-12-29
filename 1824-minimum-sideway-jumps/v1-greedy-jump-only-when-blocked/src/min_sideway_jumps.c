#include "min_sideway_jumps.h"

int min_side_jumps(const int *obstacles, int n) {
    int lane = 2, jumps = 0;
    for (int i = 0; i + 1 < n; i++) {
        if (obstacles[i + 1] != lane) continue;
        jumps++;
        if (obstacles[i] != 0) { /* only one other lane is free at this point */
            lane = 6 - lane - obstacles[i];
            continue;
        }
        int k = i + 1; /* the next obstacle in one of the other two lanes decides */
        while (k < n && (obstacles[k] == lane || obstacles[k] == 0)) k++;
        lane = k == n ? lane % 3 + 1 : 6 - lane - obstacles[k];
    }
    return jumps;
}
