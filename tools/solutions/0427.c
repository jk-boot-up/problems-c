//// h
/* Node of a quad tree: a leaf stands for a square of equal cells, any other node has four children. */
typedef struct Node {
    bool val;
    bool is_leaf;
    struct Node *top_left, *top_right, *bottom_left, *bottom_right;
} Node;

/* Builds the quad tree of an n x n grid of 0 and 1, where n is a power of two. The caller frees every node. */
Node *construct(int n, int grid[n][n]);
//// v1
static Node *new_node(Node content) {
    Node *node = xmalloc(sizeof *node);
    *node = content;
    return node;
}

static bool uniform(int n, int g[n][n], int r, int c, int size) {
    for (int i = r; i < r + size; i++) {
        for (int j = c; j < c + size; j++) {
            if (g[i][j] != g[r][c]) return false;
        }
    }
    return true;
}

static Node *build(int n, int g[n][n], int r, int c, int size) {
    if (uniform(n, g, r, c, size)) return new_node((Node){.val = g[r][c] == 1, .is_leaf = true});
    int h = size / 2;
    Node *tl = build(n, g, r, c, h), *tr = build(n, g, r, c + h, h);
    Node *bl = build(n, g, r + h, c, h), *br = build(n, g, r + h, c + h, h);
    return new_node((Node){true, false, tl, tr, bl, br});
}

Node *construct(int n, int grid[n][n]) {
    return build(n, grid, 0, 0, n);
}
//// v2
static Node *new_node(Node content) {
    Node *node = xmalloc(sizeof *node);
    *node = content;
    return node;
}

static Node *build(int n, int g[n][n], int r, int c, int size) {
    if (size == 1) return new_node((Node){.val = g[r][c] == 1, .is_leaf = true});
    int h = size / 2;
    Node *tl = build(n, g, r, c, h), *tr = build(n, g, r, c + h, h);
    Node *bl = build(n, g, r + h, c, h), *br = build(n, g, r + h, c + h, h);
    bool leaves = tl->is_leaf && tr->is_leaf && bl->is_leaf && br->is_leaf;
    if (leaves && tl->val == tr->val && tr->val == bl->val && bl->val == br->val) {
        free(tr);
        free(bl);
        free(br);
        return tl; /* one leaf stands for all four */
    }
    return new_node((Node){true, false, tl, tr, bl, br});
}

Node *construct(int n, int grid[n][n]) {
    return build(n, grid, 0, 0, n);
}
//// test
/* Writes "0" or "1" for a leaf and "(....)" for a node with its four children, and frees the tree. */
static void write_and_free(Node *n, StrBuf *out) {
    if (n->is_leaf) {
        sb_char(out, n->val ? '1' : '0');
    } else {
        sb_char(out, '(');
        write_and_free(n->top_left, out);
        write_and_free(n->top_right, out);
        write_and_free(n->bottom_left, out);
        write_and_free(n->bottom_right, out);
        sb_char(out, ')');
    }
    free(n);
}

static char *text(Node *root) {
    StrBuf out = {0};
    write_and_free(root, &out);
    return sb_take(&out);
}

TEST(checkerboard) {
    int g[][2] = {{0, 1}, {1, 0}};
    CHECK_STR_FREE("(0110)", text(construct(2, g)));
}

TEST(uniform) {
    int g[][2] = {{1, 1}, {1, 1}};
    CHECK_STR_FREE("1", text(construct(2, g)));
}

TEST(mixed) {
    int g[][4] = {{1, 1, 0, 0}, {1, 1, 0, 0}, {1, 1, 1, 1}, {1, 1, 1, 1}};
    CHECK_STR_FREE("(1011)", text(construct(4, g)));
}

TEST(two_levels) {
    int g[][4] = {{1, 1, 0, 1}, {1, 1, 0, 0}, {0, 0, 1, 1}, {0, 0, 1, 1}};
    CHECK_STR_FREE("(1(0100)01)", text(construct(4, g)));
}
