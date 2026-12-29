#include "linked_list_cycle_ii.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *detect_cycle(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) { /* the entrance is as far from here as from the head */
            while (head != slow) {
                head = head->next;
                slow = slow->next;
            }
            return head;
        }
    }
    return NULL;
}
