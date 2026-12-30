#include "parking_system.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct ParkingSystem {
    int capacity[4];
    Vec parked; /* the type of each car */
};

ParkingSystem *parking_system_create(int big, int medium, int small) {
    ParkingSystem *p = xmalloc(sizeof *p);
    *p = (ParkingSystem){.capacity = {0, big, medium, small}};
    return p;
}

bool parking_system_add_car(ParkingSystem *p, int car_type) {
    int same = 0;
    for (int i = 0; i < p->parked.len; i++) same += p->parked.data[i] == car_type;
    if (same == p->capacity[car_type]) return false;
    vec_push(&p->parked, car_type);
    return true;
}

void parking_system_free(ParkingSystem *p) {
    vec_free(&p->parked);
    free(p);
}
