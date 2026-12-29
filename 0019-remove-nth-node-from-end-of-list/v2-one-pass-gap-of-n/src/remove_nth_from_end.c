#include "remove_nth_from_end.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *remove_nth_from_end(ListNode *head, int n) {
    ListNode dummy = {0, head}, *fast = &dummy, *slow = &dummy;
    for (int i = 0; i <= n; i++) fast = fast->next;
    while (fast) {
        fast = fast->next;
        slow = slow->next;
    }
    ListNode *target = slow->next;
    slow->next = target->next;
    free(target);
    return dummy.next;
}
