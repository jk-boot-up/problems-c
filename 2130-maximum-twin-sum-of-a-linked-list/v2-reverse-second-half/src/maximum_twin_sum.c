#include "maximum_twin_sum.h"

#include <stdlib.h>

#include "list_node.h"
#include "util.h"

static ListNode *reverse(ListNode *head) {
    ListNode *prev = NULL;
    while (head) {
        ListNode *next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

int pair_sum(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode *last = reverse(slow);
    int best = 0;
    for (const ListNode *a = head, *b = last; b; a = a->next, b = b->next) best = imax(best, a->val + b->val);
    reverse(last); /* put the second half back */
    return best;
}
