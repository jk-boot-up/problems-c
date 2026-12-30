#include "bst_iterator.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "vec.h"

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
