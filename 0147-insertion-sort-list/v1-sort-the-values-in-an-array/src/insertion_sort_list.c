#include "insertion_sort_list.h"

#include "list_node.h"
#include "vec.h"

ListNode *insertion_sort_list(ListNode *head) {
    Vec values = {0};
    for (const ListNode *n = head; n; n = n->next) vec_push(&values, n->val);
    for (int i = 1; i < values.len; i++) {
        int x = values.data[i], j = i;
        for (; j > 0 && values.data[j - 1] > x; j--) values.data[j] = values.data[j - 1];
        values.data[j] = x;
    }
    int i = 0;
    for (ListNode *n = head; n; n = n->next) n->val = values.data[i++];
    vec_free(&values);
    return head;
}
