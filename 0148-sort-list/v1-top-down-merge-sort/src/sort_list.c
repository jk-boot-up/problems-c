#include "sort_list.h"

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

ListNode *sort_list(ListNode *head) {
    if (!head || !head->next) return head;
    ListNode *slow = head, *fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode *right = slow->next;
    slow->next = NULL;
    return merge(sort_list(head), sort_list(right));
}
