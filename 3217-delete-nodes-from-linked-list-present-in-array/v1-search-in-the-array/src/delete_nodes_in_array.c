#include "delete_nodes_in_array.h"

#include <stdbool.h>
#include <stdlib.h>

#include "list_node.h"

ListNode *modified_list(const int *nums, int m, ListNode *head) {
    ListNode dummy = {.next = head};
    for (ListNode *node = &dummy; node->next;) {
        ListNode *next = node->next;
        bool found = false;
        for (int i = 0; i < m; i++) found |= nums[i] == next->val;
        if (!found) {
            node = next;
            continue;
        }
        node->next = next->next;
        free(next);
    }
    return dummy.next;
}
