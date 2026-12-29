#include "car_pooling.h"

#include <stdbool.h>

bool car_pooling(int (*trips)[3], int n, int capacity) {
    for (int i = 0; i < n; i++) {
        int now = trips[i][1], passengers = 0;
        for (int j = 0; j < n; j++) {
            if (trips[j][1] <= now && now < trips[j][2]) passengers += trips[j][0];
        }
        if (passengers > capacity) return false;
    }
    return true;
}
