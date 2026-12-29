#include "linked_list_cycle.h"

#include <stdbool.h>

#include "list_node.h"

bool has_cycle(const ListNode *head) {
    const ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}
