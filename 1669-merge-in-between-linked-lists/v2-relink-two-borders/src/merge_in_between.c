#include "merge_in_between.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *merge_in_between(ListNode *list1, int a, int b, ListNode *list2) {
    ListNode *before = list1, *tail = list2;
    for (int i = 1; i < a; i++) before = before->next;
    ListNode *after = before->next;
    for (int i = a; i <= b; i++) { /* these nodes are not needed any more */
        ListNode *next = after->next;
        free(after);
        after = next;
    }
    before->next = list2;
    while (tail->next) tail = tail->next;
    tail->next = after;
    return list1;
}
