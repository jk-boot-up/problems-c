#ifndef WORD_SEARCH_H
#define WORD_SEARCH_H

#include <stdbool.h>

/*
 * Returns whether the word can be spelled by walking over side by side cells, using no cell twice. The rows of the board
 * are strings; it has at most 36 cells, is changed during the search and restored.
 */
bool exist(int m, int n, char board[m][n + 1], const char *word);

#endif
