#include "delete_nodes_in_array.h"

#include <stdlib.h>

#include "hash_map.h"
#include "list_node.h"

ListNode *modified_list(const int *nums, int m, ListNode *head) {
    HashMap removed = {0};
    for (int i = 0; i < m; i++) map_add(&removed, nums[i]);
    ListNode dummy = {.next = head};
    for (ListNode *node = &dummy; node->next;) {
        ListNode *next = node->next;
        if (!map_has(&removed, next->val)) {
            node = next;
            continue;
        }
        node->next = next->next;
        free(next);
    }
    map_free(&removed);
    return dummy.next;
}
