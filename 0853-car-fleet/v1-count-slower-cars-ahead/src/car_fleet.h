#ifndef CAR_FLEET_H
#define CAR_FLEET_H

/* Cars drive to target and never pass each other. Returns in how many groups the n cars arrive. */
int car_fleet(int target, const int *position, const int *speed, int n);

#endif
