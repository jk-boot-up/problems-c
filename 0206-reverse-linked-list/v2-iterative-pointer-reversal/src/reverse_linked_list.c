#include "reverse_linked_list.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *reverse_list(ListNode *head) {
    ListNode *prev = NULL, *cur = head;
    while (cur) {
        ListNode *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}
