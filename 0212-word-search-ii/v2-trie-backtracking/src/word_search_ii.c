#include "word_search_ii.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

typedef struct Node {
    struct Node *children[26];
    const char *word; /* the word that ends here, until it is found */
} Node;

static void node_free(Node *node) {
    if (!node) return;
    for (int i = 0; i < 26; i++) node_free(node->children[i]);
    free(node);
}

static void dfs(int m, int n, char board[m][n + 1], int r, int c, const Node *parent, StrVec *found) {
    if (r < 0 || c < 0 || r >= m || c >= n) return;
    char ch = board[r][c];
    if (ch == '#' || !parent->children[ch - 'a']) return;
    Node *node = parent->children[ch - 'a'];
    if (node->word) {
        strvec_push(found, copy_str(node->word));
        node->word = NULL;
    }
    board[r][c] = '#'; /* in use */
    dfs(m, n, board, r + 1, c, node, found);
    dfs(m, n, board, r - 1, c, node, found);
    dfs(m, n, board, r, c + 1, node, found);
    dfs(m, n, board, r, c - 1, node, found);
    board[r][c] = ch;
}

StrVec find_words(int m, int n, char board[m][n + 1], char *const *words, int count) {
    Node *root = xcalloc(1, sizeof *root);
    for (int i = 0; i < count; i++) {
        Node *node = root;
        for (const char *c = words[i]; *c; c++) {
            Node **child = &node->children[*c - 'a'];
            if (!*child) *child = xcalloc(1, sizeof **child);
            node = *child;
        }
        node->word = words[i];
    }
    StrVec found = {0};
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) dfs(m, n, board, r, c, root, &found);
    }
    node_free(root);
    return found;
}
