#ifndef SORTED_LIST_TO_BST_H
#define SORTED_LIST_TO_BST_H

#include "list_node.h"
#include "tree_node.h"

/* Builds a search tree with the smallest possible height from a sorted list. The list stays as it is. */
TreeNode *sorted_list_to_bst(const ListNode *head);

#endif
