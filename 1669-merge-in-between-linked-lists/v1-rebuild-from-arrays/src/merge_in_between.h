#ifndef MERGE_IN_BETWEEN_H
#define MERGE_IN_BETWEEN_H

#include "list_node.h"

/*
 * Replaces the nodes a to b (counted from 0, a >= 1, b not the last one) of list1 by list2. Returns the new list. Both lists
 * are used up: the caller frees only the result.
 */
ListNode *merge_in_between(ListNode *list1, int a, int b, ListNode *list2);

#endif
