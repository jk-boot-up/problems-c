#ifndef VOWEL_STRINGS_IN_RANGES_H
#define VOWEL_STRINGS_IN_RANGES_H

/*
 * Writes to answer[i], for each of the count queries {from, to}, how many of the words from to to start and end with a
 * vowel.
 */
void vowel_strings(char *const *words, int n, int (*queries)[2], int count, int *answer);

#endif
