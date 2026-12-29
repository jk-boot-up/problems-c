#include "insertion_sort_list.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *insertion_sort_list(ListNode *head) {
    ListNode dummy = {0, NULL}, *before = &dummy; /* the sorted list follows dummy */
    for (ListNode *cur = head, *next; cur; cur = next) {
        next = cur->next;
        if (before == &dummy || before->val >= cur->val) before = &dummy; /* start again */
        while (before->next && before->next->val < cur->val) before = before->next;
        cur->next = before->next;
        before->next = cur;
    }
    return dummy.next;
}
