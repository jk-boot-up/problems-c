#include "middle_of_linked_list.h"

#include "list_node.h"

ListNode *middle_node(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}
