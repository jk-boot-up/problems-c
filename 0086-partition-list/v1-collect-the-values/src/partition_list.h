#ifndef PARTITION_LIST_H
#define PARTITION_LIST_H

#include "list_node.h"

/* Moves the nodes smaller than x before the others, keeping the order within both parts. Returns the head. */
ListNode *partition(ListNode *head, int x);

#endif
