#include "swap_nodes_in_pairs.h"

#include "list_node.h"

ListNode *swap_pairs(ListNode *head) {
    if (!head || !head->next) return head;
    ListNode *second = head->next;
    head->next = swap_pairs(second->next);
    second->next = head;
    return second;
}
