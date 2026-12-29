#include "remove_list_elements.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *remove_elements(ListNode *head, int val) {
    if (!head) return NULL;
    head->next = remove_elements(head->next, val);
    if (head->val != val) return head;
    ListNode *rest = head->next;
    free(head);
    return rest;
}
