#ifndef VOWEL_SPELLCHECKER_H
#define VOWEL_SPELLCHECKER_H

/*
 * Looks up each of the count queries in the list of n words: first exactly, then without regard to small and capital letters,
 * then also with any vowels exchanged; the first word that fits wins. Writes a pointer to the word, or to "", to out for each
 * query. The strings still belong to the list.
 */
void spellchecker(char *const *wordlist, int n, char *const *queries, int count, const char **out);

#endif
