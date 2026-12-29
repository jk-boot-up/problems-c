#include "swap_nodes_in_list.h"

#include "list_node.h"
#include "util.h"

ListNode *swap_nodes(ListNode *head, int k) {
    ListNode *fast = head, *slow = head;
    for (int i = 1; i < k; i++) fast = fast->next;
    ListNode *first = fast;
    while (fast->next) {
        fast = fast->next;
        slow = slow->next;
    }
    swap_int(&first->val, &slow->val);
    return head;
}
