#ifndef CODEC_H
#define CODEC_H

#include "tree_node.h"

/* Writes the tree as text. The caller frees it. */
char *serialize(const TreeNode *root);
/* Builds the tree that serialize wrote as data. The caller frees it. */
TreeNode *deserialize(const char *data);

#endif
