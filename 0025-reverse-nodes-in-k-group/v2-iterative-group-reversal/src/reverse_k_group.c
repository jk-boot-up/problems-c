#include "reverse_k_group.h"

#include <stdbool.h>

#include "list_node.h"

ListNode *reverse_k_group(ListNode *head, int k) {
    ListNode dummy = {0, head}, *group_prev = &dummy;
    while (true) {
        ListNode *kth = group_prev;
        for (int i = 0; i < k && kth; i++) kth = kth->next;
        if (!kth) break;
        ListNode *group_next = kth->next, *prev = group_next, *cur = group_prev->next;
        while (cur != group_next) {
            ListNode *next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }
        ListNode *old_head = group_prev->next;
        group_prev->next = kth;
        group_prev = old_head;
    }
    return dummy.next;
}
