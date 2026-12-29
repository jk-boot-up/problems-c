#ifndef CAR_POOLING_H
#define CAR_POOLING_H

#include <stdbool.h>

/* Each trip is {passengers, from, to} with places from 0 to 1,000. Returns whether the car never holds more than capacity. */
bool car_pooling(int (*trips)[3], int n, int capacity);

#endif
