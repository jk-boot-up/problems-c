#include "car_fleet.h"

#include <stdbool.h>

int car_fleet(int target, const int *position, const int *speed, int n) {
    int fleets = 0;
    for (int i = 0; i < n; i++) {
        bool leads = true;
        for (int j = 0; j < n && leads; j++) {
            bool ahead = position[j] > position[i];
            bool slower = (long long)(target - position[j]) * speed[i] >= (long long)(target - position[i]) * speed[j];
            if (ahead && slower) leads = false;
        }
        if (leads) fleets++;
    }
    return fleets;
}
