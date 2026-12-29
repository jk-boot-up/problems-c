#include "heaters.h"

#include <stdlib.h>

#include "util.h"

int find_radius(const int *houses, int m, const int *heaters, int n) {
    int *house = copy_ints(houses, m), *heater = copy_ints(heaters, n), radius = 0;
    sort_ints(house, m);
    sort_ints(heater, n);
    for (int i = 0, j = 0; i < m; i++) {
        while (j + 1 < n && abs(heater[j + 1] - house[i]) <= abs(heater[j] - house[i])) j++;
        radius = imax(radius, abs(heater[j] - house[i]));
    }
    free(house);
    free(heater);
    return radius;
}
