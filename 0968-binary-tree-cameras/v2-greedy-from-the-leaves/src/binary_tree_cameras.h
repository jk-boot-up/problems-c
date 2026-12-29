#ifndef BINARY_TREE_CAMERAS_H
#define BINARY_TREE_CAMERAS_H

#include "tree_node.h"

/* A camera watches its node, the parent and the children. Returns the fewest cameras that watch all nodes. */
int min_camera_cover(const TreeNode *root);

#endif
