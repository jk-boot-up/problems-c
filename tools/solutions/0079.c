//// h
/*
 * Returns whether the word can be spelled by walking over side by side cells, using no cell twice. The rows of the board
 * are strings; it has at most 36 cells, is changed during the search and restored.
 */
bool exist(int m, int n, char board[m][n + 1], const char *word);
//// v1
typedef struct {
    int cell;           /* r * n + c */
    uint64_t visited;   /* one bit per cell */
} Path;

static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

bool exist(int m, int n, char board[m][n + 1], const char *word) {
    int size = 0;
    Path *paths = xmalloc((size_t)(m * n) * sizeof *paths);
    for (int i = 0; i < m * n; i++) {
        if (board[i / n][i % n] == word[0]) paths[size++] = (Path){i, (uint64_t)1 << i};
    }
    for (int k = 1; word[k] && size > 0; k++) {
        Path *longer = xmalloc((size_t)(4 * size) * sizeof *longer);
        int count = 0;
        for (int i = 0; i < size; i++) {
            for (int d = 0; d < 4; d++) {
                int r = paths[i].cell / n + DIRS[d][0], c = paths[i].cell % n + DIRS[d][1];
                if (r < 0 || c < 0 || r == m || c == n || board[r][c] != word[k]) continue;
                uint64_t bit = (uint64_t)1 << (r * n + c);
                if (!(paths[i].visited & bit)) longer[count++] = (Path){r * n + c, paths[i].visited | bit};
            }
        }
        free(paths);
        paths = longer;
        size = count;
    }
    free(paths);
    return size > 0;
}
//// v2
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
//// test
#define BOARD CGRID(4, "ABCE", "SFCS", "ADEE")

TEST(searches) {
    CHECK(exist(BOARD, "ABCCED"));
    CHECK(exist(BOARD, "SEE"));
    CHECK(!exist(BOARD, "ABCB"));
    CHECK(exist(BOARD, "ASADFBCCEESE"));
}
