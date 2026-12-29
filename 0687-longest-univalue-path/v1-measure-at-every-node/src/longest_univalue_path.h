#ifndef LONGEST_UNIVALUE_PATH_H
#define LONGEST_UNIVALUE_PATH_H

#include "tree_node.h"

/* Returns the number of edges on the longest path whose nodes all have the same value; it may bend at one node. */
int longest_univalue_path(const TreeNode *root);

#endif
