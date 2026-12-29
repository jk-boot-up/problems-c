#include "rotate_list.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *rotate_right(ListNode *head, int k) {
    if (!head || !head->next) return head;
    for (int round = k % list_length(head); round > 0; round--) {
        ListNode *before_last = head;
        while (before_last->next->next) before_last = before_last->next;
        ListNode *last = before_last->next;
        before_last->next = NULL;
        last->next = head;
        head = last;
    }
    return head;
}
