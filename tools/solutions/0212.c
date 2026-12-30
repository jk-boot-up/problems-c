//// h
/*
 * Returns the distinct words that can be spelled by walking over side by side cells, using no cell twice per word. The rows
 * of the board are strings; it is changed during the search and restored. The caller frees the result.
 */
StrVec find_words(int m, int n, char board[m][n + 1], char *const *words, int count);
//// v1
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
//// v2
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
//// test
TEST(example) {
    CHECK_STRVEC_ANY("[eat,oath]", find_words(CGRID(4, "oaan", "etae", "ihkr", "iflv"), STRS("oath", "pea", "eat", "rain")));
}

TEST(cell_used_once) {
    CHECK_STRVEC("[]", find_words(CGRID(2, "ab", "cd"), STRS("abcb")));
}

TEST(duplicates_reported_once) {
    CHECK_STRVEC("[aa]", find_words(CGRID(2, "aa"), STRS("aa")));
}
