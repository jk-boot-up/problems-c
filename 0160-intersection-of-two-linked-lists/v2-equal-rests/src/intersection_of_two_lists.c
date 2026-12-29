#include "intersection_of_two_lists.h"

#include "list_node.h"

ListNode *get_intersection_node(ListNode *head_a, ListNode *head_b) {
    int extra = list_length(head_a) - list_length(head_b);
    for (; extra > 0; extra--) head_a = head_a->next;
    for (; extra < 0; extra++) head_b = head_b->next;
    while (head_a != head_b) {
        head_a = head_a->next;
        head_b = head_b->next;
    }
    return head_a;
}
