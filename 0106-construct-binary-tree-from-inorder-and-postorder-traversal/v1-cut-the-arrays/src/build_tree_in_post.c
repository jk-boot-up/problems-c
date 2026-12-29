#include "build_tree_in_post.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *build_tree(const int *inorder, const int *postorder, int n) {
    if (n == 0) return NULL;
    int root = postorder[n - 1], i = 0;
    while (inorder[i] != root) i++;
    /* The parts are not copied: a part is a pointer to its beginning and a length. */
    TreeNode *left = build_tree(inorder, postorder, i);
    TreeNode *right = build_tree(inorder + i + 1, postorder + i, n - 1 - i);
    return tree_node(root, left, right);
}
