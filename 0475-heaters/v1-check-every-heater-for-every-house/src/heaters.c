#include "heaters.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

int find_radius(const int *houses, int m, const int *heaters, int n) {
    int radius = 0;
    for (int i = 0; i < m; i++) {
        int nearest = INT_MAX;
        for (int j = 0; j < n; j++) nearest = imin(nearest, abs(heaters[j] - houses[i]));
        radius = imax(radius, nearest);
    }
    return radius;
}
