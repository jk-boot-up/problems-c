#include "reverse_linked_list.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *reverse_list(ListNode *head) {
    if (!head || !head->next) return head;
    ListNode *new_head = reverse_list(head->next);
    head->next->next = head;
    head->next = NULL;
    return new_head;
}
