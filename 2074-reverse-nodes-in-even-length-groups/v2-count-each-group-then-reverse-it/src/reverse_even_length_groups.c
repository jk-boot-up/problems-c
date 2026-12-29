#include "reverse_even_length_groups.h"

#include "list_node.h"

ListNode *reverse_even_length_groups(ListNode *head) {
    ListNode *end = head; /* the last node of the finished part */
    for (int size = 2; end->next; size++) {
        int count = 0;
        ListNode *last = end;
        for (; count < size && last->next; count++) last = last->next;
        if (count % 2 == 0) {
            ListNode *first = end->next;
            for (int k = 1; k < count; k++) { /* move the node behind first to the front */
                ListNode *moved = first->next;
                first->next = moved->next;
                moved->next = end->next;
                end->next = moved;
            }
            last = first;
        }
        end = last;
    }
    return head;
}
