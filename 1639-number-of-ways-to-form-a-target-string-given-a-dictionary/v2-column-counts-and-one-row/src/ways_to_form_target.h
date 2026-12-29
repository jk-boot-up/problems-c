#ifndef WAYS_TO_FORM_TARGET_H
#define WAYS_TO_FORM_TARGET_H

/*
 * Builds target from left to right: each letter comes from any of the count words (all equally long), from a column to the
 * right of the previous one. Returns the number of ways, modulo 1,000,000,007.
 */
int num_ways(char *const *words, int count, const char *target);

#endif
