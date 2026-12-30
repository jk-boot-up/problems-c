//// h
/*
 * Returns whether the nodes with the values x and y have the same depth but different parents. All values are different.
 */
bool is_cousins(const TreeNode *root, int x, int y);
//// v1
typedef struct {
    const TreeNode *parent;
    int depth;
} Place;

static void search(const TreeNode *t, const TreeNode *parent, int depth, int x, int y, Place *px, Place *py) {
    if (!t) return;
    if (t->val == x) *px = (Place){parent, depth};
    if (t->val == y) *py = (Place){parent, depth};
    search(t->left, t, depth + 1, x, y, px, py);
    search(t->right, t, depth + 1, x, y, px, py);
}

bool is_cousins(const TreeNode *root, int x, int y) {
    Place px = {0}, py = {0};
    search(root, NULL, 0, x, y, &px, &py);
    return px.depth == py.depth && px.parent != py.parent;
}
//// v2
bool is_cousins(const TreeNode *root, int x, int y) {
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0, found = 0;
    bool siblings = false;
    queue[tail++] = root;
    while (head < tail && found == 0) {
        for (int end = tail; head < end; head++) {
            const TreeNode *both[] = {queue[head]->left, queue[head]->right};
            int children = 0; /* how many are x or y */
            for (int i = 0; i < 2; i++) {
                if (!both[i]) continue;
                queue[tail++] = both[i];
                children += both[i]->val == x || both[i]->val == y;
            }
            siblings |= children == 2;
            found += children;
        }
    }
    free(queue);
    return found == 2 && !siblings;
}
//// sub
**O(n)** — the widest level. => **O(n)** — the queue.
//// test
static void check(bool expected, TreeNode *root, int x, int y) {
    CHECK(is_cousins(root, x, y) == expected);
    tree_free(root);
}

TEST(examples) {
    check(false, TREE(1, 2, 3, 4), 4, 3);
    check(true, TREE(1, 2, 3, NIL, 4, NIL, 5), 5, 4);
    check(false, TREE(1, 2, 3, NIL, 4), 2, 3);
    check(false, TREE(1, 2), 1, 2);
}
