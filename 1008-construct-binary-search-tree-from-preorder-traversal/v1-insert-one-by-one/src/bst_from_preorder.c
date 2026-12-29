#include "bst_from_preorder.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *bst_from_preorder(const int *preorder, int n) {
    TreeNode *root = NULL;
    for (int i = 0; i < n; i++) {
        TreeNode **link = &root; /* go to the free place */
        while (*link) link = preorder[i] < (*link)->val ? &(*link)->left : &(*link)->right;
        *link = tree_node(preorder[i], NULL, NULL);
    }
    return root;
}
