#ifndef MOST_COMMON_WORD_H
#define MOST_COMMON_WORD_H

/*
 * Returns the most frequent word of the text, in small letters, that is not one of the count banned words. All characters
 * except letters separate words. The caller frees the result.
 */
char *most_common_word(const char *paragraph, char *const *banned, int count);

#endif
