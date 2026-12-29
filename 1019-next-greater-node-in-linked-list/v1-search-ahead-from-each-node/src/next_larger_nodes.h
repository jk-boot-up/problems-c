#ifndef NEXT_LARGER_NODES_H
#define NEXT_LARGER_NODES_H

#include "list_node.h"

/*
 * Returns for each node of the list the value of the first later node with a larger value, or 0, and stores the number of
 * nodes in size. The caller frees the array.
 */
int *next_larger_nodes(const ListNode *head, int *size);

#endif
