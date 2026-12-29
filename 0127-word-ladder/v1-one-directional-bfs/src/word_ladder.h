#ifndef WORD_LADDER_H
#define WORD_LADDER_H

/* Returns the number of words on the shortest one-letter-at-a-time ladder from begin_word to end_word, or 0. */
int ladder_length(const char *begin_word, const char *end_word, char *const *word_list, int n);

#endif
