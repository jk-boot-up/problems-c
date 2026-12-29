#include "linked_list_cycle_ii.h"

#include "hash_map.h"
#include "list_node.h"

ListNode *detect_cycle(ListNode *head) {
    HashMap seen = {0}; /* the addresses of the nodes, used as a set */
    while (head && map_add(&seen, (long long)(intptr_t)head)) head = head->next;
    map_free(&seen);
    return head;
}
