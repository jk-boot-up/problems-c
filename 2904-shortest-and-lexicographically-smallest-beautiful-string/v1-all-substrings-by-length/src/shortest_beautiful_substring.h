#ifndef SHORTEST_BEAUTIFUL_SUBSTRING_H
#define SHORTEST_BEAUTIFUL_SUBSTRING_H

/*
 * Returns the shortest substring of s (zeros and ones) with exactly k >= 1 ones; of several the alphabetically first one, and
 * "" if there is none. The caller frees the result.
 */
char *shortest_beautiful_substring(const char *s, int k);

#endif
