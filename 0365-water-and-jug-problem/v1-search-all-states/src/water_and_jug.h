#ifndef WATER_AND_JUG_H
#define WATER_AND_JUG_H

#include <stdbool.h>

/* Two jugs hold x and y litres. Returns whether filling, emptying and pouring can leave exactly target litres in them. */
bool can_measure_water(int x, int y, int target);

#endif
