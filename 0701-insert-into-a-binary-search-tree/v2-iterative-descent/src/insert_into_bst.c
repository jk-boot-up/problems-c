#include "insert_into_bst.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *insert_into_bst(TreeNode *root, int val) {
    TreeNode **link = &root; /* the pointer that will lead to the new node */
    while (*link) link = val < (*link)->val ? &(*link)->left : &(*link)->right;
    *link = tree_node(val, NULL, NULL);
    return root;
}
