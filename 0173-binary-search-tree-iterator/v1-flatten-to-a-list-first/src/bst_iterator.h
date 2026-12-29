#ifndef BST_ITERATOR_H
#define BST_ITERATOR_H

#include <stdbool.h>

#include "tree_node.h"

/* Walks a binary search tree in increasing order. The tree must outlive the iterator. */
typedef struct BSTIterator BSTIterator;

BSTIterator *bst_iterator_create(const TreeNode *root);
int bst_iterator_next(BSTIterator *it);
bool bst_iterator_has_next(const BSTIterator *it);
void bst_iterator_free(BSTIterator *it);

#endif
