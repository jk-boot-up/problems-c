#ifndef PALINDROME_LINKED_LIST_H
#define PALINDROME_LINKED_LIST_H

#include <stdbool.h>

#include "list_node.h"

/* Returns whether the values read the same both ways. The list may be changed for a while, but it is restored. */
bool is_palindrome(ListNode *head);

#endif
