#ifndef KEYS_AND_ROOMS_H
#define KEYS_AND_ROOMS_H

#include <stdbool.h>

#include "vec.h"

/* Only room 0 is open; rooms[i] lists the rooms whose keys lie in room i. Returns whether all n rooms can be opened. */
bool can_visit_all_rooms(const Vec *rooms, int n);

#endif
