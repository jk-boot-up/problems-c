#include "deduplicate_sorted_list.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *delete_duplicates(ListNode *head) {
    if (!head || !head->next) return head;
    head->next = delete_duplicates(head->next);
    if (head->val != head->next->val) return head;
    ListNode *rest = head->next;
    free(head);
    return rest;
}
