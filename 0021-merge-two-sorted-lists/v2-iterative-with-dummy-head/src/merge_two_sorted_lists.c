#include "merge_two_sorted_lists.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *merge_two_lists(ListNode *list1, ListNode *list2) {
    ListNode dummy = {0, NULL}, *tail = &dummy;
    while (list1 && list2) {
        if (list1->val <= list2->val) {
            tail->next = list1;
            list1 = list1->next;
        } else {
            tail->next = list2;
            list2 = list2->next;
        }
        tail = tail->next;
    }
    tail->next = list1 ? list1 : list2;
    return dummy.next;
}
