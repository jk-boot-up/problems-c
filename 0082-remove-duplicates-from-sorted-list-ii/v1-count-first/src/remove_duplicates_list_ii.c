#include "remove_duplicates_list_ii.h"

#include <stdlib.h>

#include "hash_map.h"
#include "list_node.h"

ListNode *delete_duplicates(ListNode *head) {
    HashMap count = {0};
    for (ListNode *node = head; node; node = node->next) ++*map_at(&count, node->val);
    ListNode dummy = {0, NULL}, *tail = &dummy;
    for (ListNode *node = head, *next; node; node = next) {
        next = node->next;
        if (map_get(&count, node->val, 0) > 1) {
            free(node);
        } else {
            tail->next = node;
            tail = node;
        }
    }
    tail->next = NULL;
    map_free(&count);
    return dummy.next;
}
