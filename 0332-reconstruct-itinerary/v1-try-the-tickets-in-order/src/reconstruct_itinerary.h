#ifndef RECONSTRUCT_ITINERARY_H
#define RECONSTRUCT_ITINERARY_H

#include "vec.h"

/*
 * Each ticket is {from, to}, two airport codes of three letters. Returns the alphabetically first trip that begins at JFK
 * and uses all n tickets. The caller frees it.
 */
StrVec find_itinerary(char *(*tickets)[2], int n);

#endif
