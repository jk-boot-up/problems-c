#include "remove_nth_from_end.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *remove_nth_from_end(ListNode *head, int n) {
    int length = 0;
    for (ListNode *p = head; p; p = p->next) length++;
    ListNode dummy = {0, head}, *prev = &dummy;
    for (int i = 0; i < length - n; i++) prev = prev->next;
    ListNode *target = prev->next;
    prev->next = target->next;
    free(target);
    return dummy.next;
}
