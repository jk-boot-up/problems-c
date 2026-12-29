#ifndef ODD_EVEN_LINKED_LIST_H
#define ODD_EVEN_LINKED_LIST_H

#include "list_node.h"

/* Relinks the nodes: first those at places 1, 3, 5, ..., then the others. Returns the new head. */
ListNode *odd_even_list(ListNode *head);

#endif
