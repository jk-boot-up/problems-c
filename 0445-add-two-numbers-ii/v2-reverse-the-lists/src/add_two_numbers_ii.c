#include "add_two_numbers_ii.h"

#include <stdlib.h>

#include "list_node.h"

static ListNode *reverse(ListNode *node) {
    ListNode *before = NULL;
    while (node) {
        ListNode *next = node->next;
        node->next = before;
        before = node;
        node = next;
    }
    return before;
}

ListNode *add_two_numbers(ListNode *l1, ListNode *l2) {
    ListNode *last1 = reverse(l1), *last2 = reverse(l2), *result = NULL;
    int carry = 0;
    for (const ListNode *a = last1, *b = last2; a || b || carry > 0;) {
        if (a) {
            carry += a->val;
            a = a->next;
        }
        if (b) {
            carry += b->val;
            b = b->next;
        }
        result = list_node(carry % 10, result);
        carry /= 10;
    }
    reverse(last1); /* put the lists back */
    reverse(last2);
    return result;
}
