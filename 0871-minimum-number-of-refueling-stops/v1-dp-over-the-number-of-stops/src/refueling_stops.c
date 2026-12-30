#include "refueling_stops.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_refuel_stops(int target, int start_fuel, int (*stations)[2], int n) {
    long long *far = xcalloc((size_t)n + 1, sizeof *far); /* how far the car gets with k stops */
    far[0] = start_fuel;
    for (int i = 0; i < n; i++) {
        for (int k = i; k >= 0; k--) {
            if (far[k] >= stations[i][0]) far[k + 1] = lmax(far[k + 1], far[k] + stations[i][1]);
        }
    }
    int stops = 0;
    while (stops <= n && far[stops] < target) stops++;
    free(far);
    return stops <= n ? stops : -1;
}
