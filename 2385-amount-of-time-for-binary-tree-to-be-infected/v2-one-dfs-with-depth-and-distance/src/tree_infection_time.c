#include "tree_infection_time.h"

#include "tree_node.h"
#include "util.h"

/* Returns the depth of a subtree without the start node, or else -(distance to the start + 1). */
static int walk(const TreeNode *node, int start, int *minutes) {
    if (!node) return 0;
    int l = walk(node->left, start, minutes), r = walk(node->right, start, minutes);
    if (node->val == start) {
        *minutes = imax(l, r);
        return -1;
    }
    if (l >= 0 && r >= 0) return imax(l, r) + 1;
    int distance = -imin(l, r), other = imax(l, r);
    *minutes = imax(*minutes, distance + other);
    return -(distance + 1);
}

int amount_of_time(const TreeNode *root, int start) {
    int minutes = 0;
    walk(root, start, &minutes);
    return minutes;
}
