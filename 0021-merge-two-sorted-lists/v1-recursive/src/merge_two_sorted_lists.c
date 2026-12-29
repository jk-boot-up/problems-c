#include "merge_two_sorted_lists.h"

#include "list_node.h"

ListNode *merge_two_lists(ListNode *list1, ListNode *list2) {
    if (!list1) return list2;
    if (!list2) return list1;
    if (list1->val <= list2->val) {
        list1->next = merge_two_lists(list1->next, list2);
        return list1;
    }
    list2->next = merge_two_lists(list1, list2->next);
    return list2;
}
