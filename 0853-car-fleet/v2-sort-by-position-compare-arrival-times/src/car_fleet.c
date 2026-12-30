#include "car_fleet.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    int position;
    int speed;
} Car;

int car_fleet(int target, const int *position, const int *speed, int n) {
    Car *cars = xmalloc((size_t)n * sizeof *cars);
    for (int i = 0; i < n; i++) cars[i] = (Car){position[i], speed[i]};
    qsort(cars, (size_t)n, sizeof *cars, cmp_first);
    int fleets = 0;
    double slowest = 0;
    for (int i = n - 1; i >= 0; i--) { /* from the car next to the target */
        double time = (double)(target - cars[i].position) / cars[i].speed;
        if (time > slowest) {
            fleets++;
            slowest = time;
        }
    }
    free(cars);
    return fleets;
}
