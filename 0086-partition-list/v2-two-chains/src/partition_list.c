#include "partition_list.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *partition(ListNode *head, int x) {
    ListNode less_head = {0, NULL}, rest_head = {0, NULL}, *less = &less_head, *rest = &rest_head;
    for (ListNode *n = head; n; n = n->next) {
        if (n->val < x) {
            less->next = n;
            less = n;
        } else {
            rest->next = n;
            rest = n;
        }
    }
    rest->next = NULL;
    less->next = rest_head.next;
    return less_head.next;
}
