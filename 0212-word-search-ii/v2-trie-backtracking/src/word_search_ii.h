#ifndef WORD_SEARCH_II_H
#define WORD_SEARCH_II_H

#include "vec.h"

/*
 * Returns the distinct words that can be spelled by walking over side by side cells, using no cell twice per word. The rows
 * of the board are strings; it is changed during the search and restored. The caller frees the result.
 */
StrVec find_words(int m, int n, char board[m][n + 1], char *const *words, int count);

#endif
