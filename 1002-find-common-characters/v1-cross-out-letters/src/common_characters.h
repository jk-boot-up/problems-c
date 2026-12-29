#ifndef COMMON_CHARACTERS_H
#define COMMON_CHARACTERS_H

/*
 * Returns a string with the letters, in any order, that occur in all n words; a letter that occurs k times in every word
 * appears k times. The caller frees the result.
 */
char *common_chars(char *const *words, int n);

#endif
