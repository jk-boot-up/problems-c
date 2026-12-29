#include "delete_middle_node.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *delete_middle(ListNode *head) {
    ListNode dummy = {0, head}, *slow = &dummy;
    for (const ListNode *fast = head; fast && fast->next; fast = fast->next->next) slow = slow->next;
    ListNode *middle = slow->next; /* slow stays one node behind the middle */
    slow->next = middle->next;
    free(middle);
    return dummy.next;
}
