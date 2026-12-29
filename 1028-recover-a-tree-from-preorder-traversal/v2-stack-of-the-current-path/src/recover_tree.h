#ifndef RECOVER_TREE_H
#define RECOVER_TREE_H

#include "tree_node.h"

/*
 * traversal lists the values of a tree in preorder, each after as many dashes as its depth; an only child is a left one.
 * Returns the tree, which the caller frees.
 */
TreeNode *recover_from_preorder(const char *traversal);

#endif
