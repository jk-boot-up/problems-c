#include "remove_duplicates_list_ii.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *delete_duplicates(ListNode *head) {
    ListNode dummy = {0, head}, *prev = &dummy, *cur = head;
    while (cur) {
        if (cur->next && cur->next->val == cur->val) {
            int dup = cur->val;
            while (cur && cur->val == dup) {
                ListNode *next = cur->next;
                free(cur);
                cur = next;
            }
            prev->next = cur;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
    return dummy.next;
}
