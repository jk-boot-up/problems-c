#include "remove_list_elements.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *remove_elements(ListNode *head, int val) {
    ListNode dummy = {0, head};
    for (ListNode *at = &dummy; at->next;) {
        ListNode *next = at->next;
        if (next->val == val) {
            at->next = next->next;
            free(next);
        } else {
            at = next;
        }
    }
    return dummy.next;
}
