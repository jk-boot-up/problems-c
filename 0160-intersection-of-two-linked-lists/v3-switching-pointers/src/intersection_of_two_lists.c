#include "intersection_of_two_lists.h"

#include "list_node.h"

ListNode *get_intersection_node(ListNode *head_a, ListNode *head_b) {
    ListNode *p = head_a, *q = head_b;
    while (p != q) {
        p = p ? p->next : head_b;
        q = q ? q->next : head_a;
    }
    return p;
}
