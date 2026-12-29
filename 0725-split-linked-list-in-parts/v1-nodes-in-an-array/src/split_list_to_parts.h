#ifndef SPLIT_LIST_TO_PARTS_H
#define SPLIT_LIST_TO_PARTS_H

#include "list_node.h"

/*
 * Cuts the list into k parts whose lengths differ by at most one, the longer ones first, and writes them to out; missing
 * parts are NULL.
 */
void split_list_to_parts(ListNode *head, int k, ListNode **out);

#endif
