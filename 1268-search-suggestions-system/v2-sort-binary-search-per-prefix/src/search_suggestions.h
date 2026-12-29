#ifndef SEARCH_SUGGESTIONS_H
#define SEARCH_SUGGESTIONS_H

#include "vec.h"

/*
 * Stores in out[i] the three alphabetically first products that begin with the first i + 1 letters of search_word, or fewer
 * if there are not so many. out has a place for each letter of the word; the caller frees the lists.
 */
void suggested_products(char *const *products, int n, const char *search_word, StrVec *out);

#endif
