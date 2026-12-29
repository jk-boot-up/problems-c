#include "reorder_list.h"

#include <stdlib.h>

#include "list_node.h"

void reorder_list(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode *second = NULL, *cur = slow->next;
    slow->next = NULL;
    while (cur) { /* reverse the second half */
        ListNode *next = cur->next;
        cur->next = second;
        second = cur;
        cur = next;
    }
    for (ListNode *first = head; second;) {
        ListNode *n1 = first->next, *n2 = second->next;
        first->next = second;
        second->next = n1;
        first = n1;
        second = n2;
    }
}
