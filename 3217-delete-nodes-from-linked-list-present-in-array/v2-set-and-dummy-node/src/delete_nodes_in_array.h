#ifndef DELETE_NODES_IN_ARRAY_H
#define DELETE_NODES_IN_ARRAY_H

#include "list_node.h"

/* Removes and frees all nodes whose value is one of the m numbers. Returns the new head. */
ListNode *modified_list(const int *nums, int m, ListNode *head);

#endif
