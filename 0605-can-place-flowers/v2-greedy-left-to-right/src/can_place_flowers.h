#ifndef CAN_PLACE_FLOWERS_H
#define CAN_PLACE_FLOWERS_H

#include <stdbool.h>

/* 1 is a flower, 0 an empty place. Returns whether n more flowers fit without two flowers side by side. */
bool can_place_flowers(const int *flowerbed, int size, int n);

#endif
