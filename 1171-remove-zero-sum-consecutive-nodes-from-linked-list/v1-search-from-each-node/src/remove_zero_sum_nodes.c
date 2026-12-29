#include "remove_zero_sum_nodes.h"

#include <stdlib.h>

#include "list_node.h"

/* Frees the nodes from first up to, but without, end. */
static void free_until(ListNode *first, const ListNode *end) {
    while (first != end) {
        ListNode *next = first->next;
        free(first);
        first = next;
    }
}

ListNode *remove_zero_sum_sublists(ListNode *head) {
    ListNode dummy = {0, head};
    for (ListNode *before = &dummy; before; before = before->next) {
        int sum = 0;
        for (ListNode *n = before->next, *next; n; n = next) {
            next = n->next;
            sum += n->val;
            if (sum != 0) continue;
            free_until(before->next, next);
            before->next = next;
        }
    }
    return dummy.next;
}
