#include "partition_list.h"

#include "list_node.h"
#include "vec.h"

ListNode *partition(ListNode *head, int x) {
    Vec values = {0};
    for (ListNode *node = head; node; node = node->next) {
        if (node->val < x) vec_push(&values, node->val);
    }
    for (ListNode *node = head; node; node = node->next) {
        if (node->val >= x) vec_push(&values, node->val);
    }
    int i = 0;
    for (ListNode *node = head; node; node = node->next) node->val = values.data[i++];
    vec_free(&values);
    return head;
}
