#include "word_search_ii.h"

#include <stdbool.h>
#include <string.h>

#include "util.h"
#include "vec.h"

static bool dfs(int m, int n, char board[m][n + 1], int r, int c, const char *word) {
    if (*word == '\0') return true;
    if (r < 0 || c < 0 || r >= m || c >= n || board[r][c] != *word) return false;
    board[r][c] = '#'; /* in use */
    bool ok = dfs(m, n, board, r + 1, c, word + 1) || dfs(m, n, board, r - 1, c, word + 1)
            || dfs(m, n, board, r, c + 1, word + 1) || dfs(m, n, board, r, c - 1, word + 1);
    board[r][c] = *word;
    return ok;
}

static bool exists(int m, int n, char board[m][n + 1], const char *word) {
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (dfs(m, n, board, r, c, word)) return true;
        }
    }
    return false;
}

StrVec find_words(int m, int n, char board[m][n + 1], char *const *words, int count) {
    StrVec found = {0};
    for (int i = 0; i < count; i++) {
        bool known = false;
        for (int k = 0; k < found.len && !known; k++) known = strcmp(found.data[k], words[i]) == 0;
        if (!known && exists(m, n, board, words[i])) strvec_push(&found, copy_str(words[i]));
    }
    return found;
}
