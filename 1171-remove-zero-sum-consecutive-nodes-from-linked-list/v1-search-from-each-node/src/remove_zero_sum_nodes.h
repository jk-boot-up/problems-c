#ifndef REMOVE_ZERO_SUM_NODES_H
#define REMOVE_ZERO_SUM_NODES_H

#include "list_node.h"

/* Removes and frees neighbouring nodes with the sum 0 until there are none left, and returns the head of the rest. */
ListNode *remove_zero_sum_sublists(ListNode *head);

#endif
