#include "merge_k_sorted_lists.h"

#include <stdlib.h>

#include "list_node.h"

static ListNode *merge(ListNode *a, ListNode *b) {
    ListNode dummy = {0, NULL}, *tail = &dummy;
    while (a && b) {
        ListNode **smaller = a->val <= b->val ? &a : &b;
        tail = tail->next = *smaller;
        *smaller = tail->next;
    }
    tail->next = a ? a : b;
    return dummy.next;
}

ListNode *merge_k_lists(ListNode **lists, int k) {
    if (k == 0) return NULL;
    for (int step = 1; step < k; step *= 2) {
        for (int i = 0; i + step < k; i += 2 * step) {
            lists[i] = merge(lists[i], lists[i + step]);
        }
    }
    return lists[0];
}
