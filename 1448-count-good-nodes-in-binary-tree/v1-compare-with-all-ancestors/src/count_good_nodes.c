#include "count_good_nodes.h"

#include "tree_node.h"
#include "vec.h"

static int count(const TreeNode *node, Vec *way) {
    if (!node) return 0;
    int good = 1;
    for (int i = 0; i < way->len; i++) {
        if (way->data[i] > node->val) good = 0;
    }
    vec_push(way, node->val);
    good += count(node->left, way) + count(node->right, way);
    vec_pop(way);
    return good;
}

int good_nodes(const TreeNode *root) {
    Vec way = {0}; /* the values from the root to the current node */
    int good = count(root, &way);
    vec_free(&way);
    return good;
}
