#ifndef MERGE_STRINGS_ALTERNATELY_H
#define MERGE_STRINGS_ALTERNATELY_H

/* Takes letters from both words in turn; the rest of the longer word follows at the end. The caller frees the result. */
char *merge_alternately(const char *word1, const char *word2);

#endif
