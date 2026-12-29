#include "word_search.h"

#include <stdbool.h>

static bool dfs(int m, int n, char b[m][n + 1], int r, int c, const char *word) {
    if (*word == '\0') return true;
    if (r < 0 || c < 0 || r >= m || c >= n || b[r][c] != *word) return false;
    b[r][c] = '#'; /* in use */
    bool found = dfs(m, n, b, r + 1, c, word + 1) || dfs(m, n, b, r - 1, c, word + 1)
               || dfs(m, n, b, r, c + 1, word + 1) || dfs(m, n, b, r, c - 1, word + 1);
    b[r][c] = *word;
    return found;
}

bool exist(int m, int n, char board[m][n + 1], const char *word) {
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (dfs(m, n, board, r, c, word)) return true;
        }
    }
    return false;
}
