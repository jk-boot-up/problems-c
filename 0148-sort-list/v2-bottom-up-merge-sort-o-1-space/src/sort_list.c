#include "sort_list.h"

#include <stdlib.h>

#include "list_node.h"

/* Cuts the list after size nodes and returns the head of the rest. */
static ListNode *split(ListNode *head, int size) {
    for (int i = 1; head && i < size; i++) head = head->next;
    if (!head) return NULL;
    ListNode *rest = head->next;
    head->next = NULL;
    return rest;
}

/* Merges a and b after tail and returns the new tail. */
static ListNode *merge(ListNode *a, ListNode *b, ListNode *tail) {
    while (a && b) {
        ListNode **smaller = a->val <= b->val ? &a : &b;
        tail = tail->next = *smaller;
        *smaller = tail->next;
    }
    tail->next = a ? a : b;
    while (tail->next) tail = tail->next;
    return tail;
}

ListNode *sort_list(ListNode *head) {
    int length = list_length(head);
    ListNode dummy = {0, head};
    for (int size = 1; size < length; size *= 2) {
        ListNode *tail = &dummy, *cur = dummy.next;
        while (cur) {
            ListNode *left = cur, *right = split(left, size);
            cur = split(right, size);
            tail = merge(left, right, tail);
        }
    }
    return dummy.next;
}
