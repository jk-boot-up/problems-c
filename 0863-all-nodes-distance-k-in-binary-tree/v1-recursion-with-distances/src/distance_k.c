#include "distance_k.h"

#include "tree_node.h"
#include "util.h"
#include "vec.h"

/* Adds the values of all nodes this deep below the node. */
static void collect(const TreeNode *node, int depth, Vec *found) {
    if (!node || depth < 0) return;
    if (depth == 0) vec_push(found, node->val);
    collect(node->left, depth - 1, found);
    collect(node->right, depth - 1, found);
}

/* Returns the distance from this node down to the target, or -1. */
static int search(const TreeNode *node, const TreeNode *target, int k, Vec *found) {
    if (!node) return -1;
    if (node == target) {
        collect(node, k, found);
        return 0;
    }
    int left = search(node->left, target, k, found);
    int right = left >= 0 ? -1 : search(node->right, target, k, found);
    if (left < 0 && right < 0) return -1;
    int distance = imax(left, right) + 1;
    if (distance == k) vec_push(found, node->val);
    else collect(left >= 0 ? node->right : node->left, k - distance - 1, found);
    return distance;
}

Vec distance_k(const TreeNode *root, const TreeNode *target, int k) {
    Vec found = {0};
    search(root, target, k, &found);
    return found;
}
