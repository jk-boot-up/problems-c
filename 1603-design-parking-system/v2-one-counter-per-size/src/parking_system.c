#include "parking_system.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

struct ParkingSystem {
    int places[4]; /* free places per type */
};

ParkingSystem *parking_system_create(int big, int medium, int small) {
    ParkingSystem *p = xmalloc(sizeof *p);
    *p = (ParkingSystem){{0, big, medium, small}};
    return p;
}

bool parking_system_add_car(ParkingSystem *p, int car_type) {
    if (p->places[car_type] == 0) return false;
    p->places[car_type]--;
    return true;
}

void parking_system_free(ParkingSystem *p) { free(p); }
