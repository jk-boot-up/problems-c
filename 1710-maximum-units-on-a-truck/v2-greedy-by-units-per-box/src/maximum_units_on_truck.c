#include "maximum_units_on_truck.h"

#include "util.h"

int maximum_units(int (*types)[2], int n, int truck_size) {
    int boxes[1001] = {0}, units = 0; /* boxes[u] = number of boxes with u units */
    for (int i = 0; i < n; i++) boxes[types[i][1]] += types[i][0];
    for (int u = 1000; u >= 1 && truck_size > 0; u--) {
        int take = imin(truck_size, boxes[u]);
        units += take * u;
        truck_size -= take;
    }
    return units;
}
