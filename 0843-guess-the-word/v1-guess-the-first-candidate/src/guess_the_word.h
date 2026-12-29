#ifndef GUESS_THE_WORD_H
#define GUESS_THE_WORD_H

/* Returns in how many of the 6 places the word has the same letter as the secret word. */
typedef int (*Guess)(const char *word);

/* The secret word is one of the n words. Calls guess until it returns 6. */
void find_secret_word(char *const *words, int n, Guess guess);

#endif
