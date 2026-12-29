#ifndef WORD_DICTIONARY_H
#define WORD_DICTIONARY_H

#include <stdbool.h>

/* A set of lowercase words; in a search, '.' stands for any letter. Release it with word_dictionary_free. */
typedef struct WordDictionary WordDictionary;

WordDictionary *word_dictionary_create(void);
void word_dictionary_add_word(WordDictionary *d, const char *word);
bool word_dictionary_search(const WordDictionary *d, const char *word);
void word_dictionary_free(WordDictionary *d);

#endif
