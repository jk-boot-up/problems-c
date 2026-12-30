//// h
/* Walks a binary search tree in increasing order. The tree must outlive the iterator. */
typedef struct BSTIterator BSTIterator;

BSTIterator *bst_iterator_create(const TreeNode *root);
int bst_iterator_next(BSTIterator *it);
bool bst_iterator_has_next(const BSTIterator *it);
void bst_iterator_free(BSTIterator *it);
//// v1
struct BSTIterator {
    Vec values;
    int index;
};

static void inorder(const TreeNode *n, Vec *out) {
    if (!n) return;
    inorder(n->left, out);
    vec_push(out, n->val);
    inorder(n->right, out);
}

BSTIterator *bst_iterator_create(const TreeNode *root) {
    BSTIterator *it = xcalloc(1, sizeof *it);
    inorder(root, &it->values);
    return it;
}

int bst_iterator_next(BSTIterator *it) { return it->values.data[it->index++]; }

bool bst_iterator_has_next(const BSTIterator *it) { return it->index < it->values.len; }

void bst_iterator_free(BSTIterator *it) {
    vec_free(&it->values);
    free(it);
}
//// v2
struct BSTIterator {
    const TreeNode **stack; /* nodes whose left side is done, the next one on top */
    int top;
};

static int height(const TreeNode *n) { return n ? 1 + imax(height(n->left), height(n->right)) : 0; }

static void push_left(BSTIterator *it, const TreeNode *n) {
    for (; n; n = n->left) it->stack[it->top++] = n;
}

BSTIterator *bst_iterator_create(const TreeNode *root) {
    BSTIterator *it = xmalloc(sizeof *it);
    it->stack = xmalloc((size_t)(height(root) + 1) * sizeof *it->stack); /* never holds more than one path */
    it->top = 0;
    push_left(it, root);
    return it;
}

int bst_iterator_next(BSTIterator *it) {
    const TreeNode *n = it->stack[--it->top];
    push_left(it, n->right);
    return n->val;
}

bool bst_iterator_has_next(const BSTIterator *it) { return it->top > 0; }

void bst_iterator_free(BSTIterator *it) {
    free(it->stack);
    free(it);
}
//// test
TEST(example) {
    TreeNode *root = TREE(7, 3, 15, NIL, NIL, 9, 20);
    BSTIterator *it = bst_iterator_create(root);
    CHECK_INT(3, bst_iterator_next(it));
    CHECK_INT(7, bst_iterator_next(it));
    CHECK(bst_iterator_has_next(it));
    CHECK_INT(9, bst_iterator_next(it));
    CHECK_INT(15, bst_iterator_next(it));
    CHECK_INT(20, bst_iterator_next(it));
    CHECK(!bst_iterator_has_next(it));
    bst_iterator_free(it);
    tree_free(root);
}

TEST(single) {
    TreeNode *root = TREE(1);
    BSTIterator *it = bst_iterator_create(root);
    CHECK_INT(1, bst_iterator_next(it));
    CHECK(!bst_iterator_has_next(it));
    bst_iterator_free(it);
    tree_free(root);
}
