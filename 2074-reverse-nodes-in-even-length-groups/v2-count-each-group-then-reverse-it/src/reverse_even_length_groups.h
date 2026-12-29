#ifndef REVERSE_EVEN_LENGTH_GROUPS_H
#define REVERSE_EVEN_LENGTH_GROUPS_H

#include "list_node.h"

/*
 * The nodes form groups with 1, 2, 3, ... nodes; the last group may be shorter. Reverses all groups with an even number of
 * nodes and returns the head.
 */
ListNode *reverse_even_length_groups(ListNode *head);

#endif
