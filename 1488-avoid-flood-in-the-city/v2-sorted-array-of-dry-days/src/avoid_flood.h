#ifndef AVOID_FLOOD_H
#define AVOID_FLOOD_H

#include <stdbool.h>

/*
 * On day i it rains on lake rains[i], or it is dry (0) and one lake can be dried. No lake may get rain while it is full.
 * Writes -1 for each rainy day and the lake to dry for each dry day to out; returns false if a flood is certain.
 */
bool avoid_flood(const int *rains, int n, int *out);

#endif
