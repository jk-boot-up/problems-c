#ifndef KIDS_WITH_CANDIES_H
#define KIDS_WITH_CANDIES_H

#include <stdbool.h>

/* Sets out[i] to whether kid i has the most candies (or as many) after getting all the extra ones. */
void kids_with_candies(const int *candies, int n, int extra_candies, bool *out);

#endif
