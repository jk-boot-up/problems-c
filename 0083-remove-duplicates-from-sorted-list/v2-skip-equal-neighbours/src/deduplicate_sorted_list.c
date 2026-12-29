#include "deduplicate_sorted_list.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *delete_duplicates(ListNode *head) {
    for (ListNode *at = head; at && at->next;) {
        ListNode *next = at->next;
        if (next->val == at->val) {
            at->next = next->next;
            free(next);
        } else {
            at = next;
        }
    }
    return head;
}
