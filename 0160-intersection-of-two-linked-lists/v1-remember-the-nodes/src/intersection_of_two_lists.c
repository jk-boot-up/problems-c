#include "intersection_of_two_lists.h"

#include "hash_map.h"
#include "list_node.h"

ListNode *get_intersection_node(ListNode *head_a, ListNode *head_b) {
    HashMap seen = {0}; /* the addresses of the nodes of the first list, used as a set */
    for (ListNode *node = head_a; node; node = node->next) map_add(&seen, (long long)(intptr_t)node);
    ListNode *node = head_b;
    while (node && !map_has(&seen, (long long)(intptr_t)node)) node = node->next;
    map_free(&seen);
    return node;
}
