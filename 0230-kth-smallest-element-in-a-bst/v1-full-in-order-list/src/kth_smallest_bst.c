#include "kth_smallest_bst.h"

#include "tree_node.h"
#include "vec.h"

static void inorder(const TreeNode *n, Vec *out) {
    if (!n) return;
    inorder(n->left, out);
    vec_push(out, n->val);
    inorder(n->right, out);
}

int kth_smallest(const TreeNode *root, int k) {
    Vec values = {0};
    inorder(root, &values);
    int kth = values.data[k - 1];
    vec_free(&values);
    return kth;
}
