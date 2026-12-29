#ifndef AVERAGE_OF_LEVELS_H
#define AVERAGE_OF_LEVELS_H

#include "tree_node.h"

/* Returns the average of every level, from top to bottom, and stores their number. The caller frees the array. */
double *average_of_levels(const TreeNode *root, int *out_n);

#endif
