#ifndef DUPLICATE_SUBTREES_H
#define DUPLICATE_SUBTREES_H

#include "tree_node.h"

/*
 * Returns one root for each kind of subtree that occurs more than once, and their number in *count. The caller frees the
 * array; the nodes still belong to the tree.
 */
const TreeNode **find_duplicate_subtrees(const TreeNode *root, int *count);

#endif
