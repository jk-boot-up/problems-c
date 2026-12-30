/* Singly linked list node used by the LeetCode list problems. */
#ifndef LIST_NODE_H
#define LIST_NODE_H

#include <stdlib.h>

#include "alloc.h"

typedef struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;

static inline ListNode *list_node(int val, ListNode *next) {
    ListNode *node = xmalloc(sizeof *node);
    node->val = val;
    node->next = next;
    return node;
}

/* Builds a list from n values and returns its head (NULL when empty). */
static inline ListNode *list_from(const int *values, int n) {
    ListNode *head = NULL;
    while (n > 0) head = list_node(values[--n], head);
    return head;
}

/* LIST(1, 2, 3) builds the list 1 -> 2 -> 3. */
#define LIST(...) list_from((const int[]){__VA_ARGS__}, (int)(sizeof((const int[]){__VA_ARGS__}) / sizeof(int)))

static inline int list_length(const ListNode *head) {
    int n = 0;
    for (; head; head = head->next) n++;
    return n;
}

static inline void list_free(ListNode *head) {
    while (head) {
        ListNode *next = head->next;
        free(head);
        head = next;
    }
}

#endif
