#ifndef DELETE_LEAVES_WITH_VALUE_H
#define DELETE_LEAVES_WITH_VALUE_H

#include "tree_node.h"

/*
 * Removes leaves with the value target until there are none left; a node that becomes a leaf counts, too. Releases the
 * removed nodes and returns the root, or NULL if nothing remains.
 */
TreeNode *remove_leaf_nodes(TreeNode *root, int target);

#endif
