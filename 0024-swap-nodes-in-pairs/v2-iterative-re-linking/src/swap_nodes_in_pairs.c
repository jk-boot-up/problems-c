#include "swap_nodes_in_pairs.h"

#include "list_node.h"

ListNode *swap_pairs(ListNode *head) {
    ListNode dummy = {0, head}, *prev = &dummy;
    while (prev->next && prev->next->next) {
        ListNode *a = prev->next, *b = a->next;
        a->next = b->next;
        b->next = a;
        prev->next = b;
        prev = a;
    }
    return dummy.next;
}
