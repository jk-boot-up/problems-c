#include "reverse_linked_list_ii.h"

#include "list_node.h"

ListNode *reverse_between(ListNode *head, int left, int right) {
    ListNode dummy = {0, head}, *prev = &dummy;
    for (int i = 1; i < left; i++) prev = prev->next;
    ListNode *cur = prev->next;
    for (int i = 0; i < right - left; i++) {
        ListNode *move = cur->next;
        cur->next = move->next;
        move->next = prev->next;
        prev->next = move;
    }
    return dummy.next;
}
