#include "rotate_list.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *rotate_right(ListNode *head, int k) {
    if (!head || !head->next) return head;
    int n = 1;
    ListNode *tail = head;
    while (tail->next) {
        tail = tail->next;
        n++;
    }
    tail->next = head; /* close the ring */
    ListNode *new_tail = head;
    for (int i = 0; i < n - k % n - 1; i++) new_tail = new_tail->next;
    ListNode *new_head = new_tail->next;
    new_tail->next = NULL;
    return new_head;
}
