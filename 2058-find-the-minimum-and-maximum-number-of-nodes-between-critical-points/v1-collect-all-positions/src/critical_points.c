#include "critical_points.h"

#include <limits.h>

#include "list_node.h"
#include "util.h"
#include "vec.h"

void nodes_between_critical_points(const ListNode *head, int out[2]) {
    Vec points = {0};
    int at = 1;
    for (const ListNode *a = head; a->next->next; a = a->next, at++) {
        int x = a->val, y = a->next->val, z = a->next->next->val;
        if ((y > x && y > z) || (y < x && y < z)) vec_push(&points, at);
    }
    out[0] = out[1] = -1;
    if (points.len > 1) {
        out[0] = INT_MAX;
        out[1] = points.data[points.len - 1] - points.data[0];
        for (int i = 1; i < points.len; i++) out[0] = imin(out[0], points.data[i] - points.data[i - 1]);
    }
    vec_free(&points);
}
