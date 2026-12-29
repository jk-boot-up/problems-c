#include "merge_in_between.h"

#include <stdlib.h>

#include "list_node.h"
#include "vec.h"

ListNode *merge_in_between(ListNode *list1, int a, int b, ListNode *list2) {
    Vec values = {0};
    int i = 0;
    for (const ListNode *n = list1; n; n = n->next, i++) {
        if (i == a) {
            for (const ListNode *m = list2; m; m = m->next) vec_push(&values, m->val);
        }
        if (i < a || i > b) vec_push(&values, n->val);
    }
    list_free(list1);
    list_free(list2);
    ListNode *head = NULL;
    while (values.len > 0) head = list_node(vec_pop(&values), head);
    vec_free(&values);
    return head;
}
