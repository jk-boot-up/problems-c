#include "add_two_numbers_ii.h"

#include <stdlib.h>

#include "list_node.h"
#include "vec.h"

ListNode *add_two_numbers(ListNode *l1, ListNode *l2) {
    Vec a = {0}, b = {0};
    for (const ListNode *n = l1; n; n = n->next) vec_push(&a, n->val);
    for (const ListNode *n = l2; n; n = n->next) vec_push(&b, n->val);
    ListNode *head = NULL;
    int carry = 0;
    while (a.len > 0 || b.len > 0 || carry > 0) {
        if (a.len > 0) carry += vec_pop(&a);
        if (b.len > 0) carry += vec_pop(&b);
        head = list_node(carry % 10, head);
        carry /= 10;
    }
    vec_free(&a);
    vec_free(&b);
    return head;
}
