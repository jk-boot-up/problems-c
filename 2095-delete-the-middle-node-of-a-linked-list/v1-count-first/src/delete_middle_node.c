#include "delete_middle_node.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *delete_middle(ListNode *head) {
    int n = list_length(head);
    ListNode dummy = {0, head}, *before = &dummy;
    for (int i = 0; i < n / 2; i++) before = before->next;
    ListNode *middle = before->next;
    before->next = middle->next;
    free(middle);
    return dummy.next;
}
