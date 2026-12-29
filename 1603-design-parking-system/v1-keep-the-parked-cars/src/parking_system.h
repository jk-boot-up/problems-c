#ifndef PARKING_SYSTEM_H
#define PARKING_SYSTEM_H

#include <stdbool.h>

/* A car park with places for big (1), medium (2) and small (3) cars. Release it with parking_system_free. */
typedef struct ParkingSystem ParkingSystem;

ParkingSystem *parking_system_create(int big, int medium, int small);
/* Parks a car if there is a place of its type; returns whether there was one. */
bool parking_system_add_car(ParkingSystem *p, int car_type);
void parking_system_free(ParkingSystem *p);

#endif
