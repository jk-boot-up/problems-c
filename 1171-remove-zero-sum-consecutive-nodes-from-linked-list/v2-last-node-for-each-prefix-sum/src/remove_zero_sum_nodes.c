#include "remove_zero_sum_nodes.h"

#include <stdlib.h>

#include "hash_map.h"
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
    HashMap last = {0}; /* prefix sum -> pointer to the last node with it */
    int sum = 0;
    for (ListNode *n = &dummy; n; n = n->next) {
        sum += n->val;
        map_put(&last, sum, (intptr_t)n);
    }
    sum = 0;
    for (ListNode *n = &dummy; n; n = n->next) {
        sum += n->val;
        ListNode *end = ((ListNode *)(intptr_t)map_get(&last, sum, 0))->next;
        free_until(n->next, end);
        n->next = end;
    }
    map_free(&last);
    return dummy.next;
}
