#include "bst_iterator.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "util.h"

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
