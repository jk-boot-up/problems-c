#ifndef HILLS_AND_VALLEYS_H
#define HILLS_AND_VALLEYS_H

/*
 * A hill is higher than the closest different numbers on both sides, a valley is lower; equal neighbours belong together.
 * Returns the number of hills and valleys.
 */
int count_hill_valley(const int *nums, int n);

#endif
