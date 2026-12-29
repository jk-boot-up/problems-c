#ifndef LINKED_LIST_CYCLE_H
#define LINKED_LIST_CYCLE_H

#include <stdbool.h>

#include "list_node.h"

/* Returns whether following the next pointers from head never ends. */
bool has_cycle(const ListNode *head);

#endif
