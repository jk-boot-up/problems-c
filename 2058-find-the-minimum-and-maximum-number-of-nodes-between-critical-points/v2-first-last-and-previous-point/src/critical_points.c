#include "critical_points.h"

#include <limits.h>

#include "list_node.h"
#include "util.h"

void nodes_between_critical_points(const ListNode *head, int out[2]) {
    int first = 0, last = 0, smallest = INT_MAX, before = head->val, at = 1;
    for (const ListNode *node = head->next; node->next; node = node->next, at++) {
        int x = node->val, after = node->next->val;
        if (x > imax(before, after) || x < imin(before, after)) {
            if (first == 0) first = at;
            else smallest = imin(smallest, at - last);
            last = at;
        }
        before = x;
    }
    out[0] = first == last ? -1 : smallest;
    out[1] = first == last ? -1 : last - first;
}
