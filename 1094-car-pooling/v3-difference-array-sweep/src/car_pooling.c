#include "car_pooling.h"

#include <stdbool.h>

bool car_pooling(int (*trips)[3], int n, int capacity) {
    int change[1001] = {0}, load = 0; /* change of the number of passengers at each place */
    for (int i = 0; i < n; i++) {
        change[trips[i][1]] += trips[i][0];
        change[trips[i][2]] -= trips[i][0];
    }
    for (int place = 0; place <= 1000; place++) {
        load += change[place];
        if (load > capacity) return false;
    }
    return true;
}
