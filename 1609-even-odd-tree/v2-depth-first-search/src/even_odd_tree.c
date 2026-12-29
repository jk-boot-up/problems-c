#include "even_odd_tree.h"

#include <stdbool.h>

#include "tree_node.h"
#include "vec.h"

/* last holds the latest value of each level. */
static bool fits(const TreeNode *node, int depth, Vec *last) {
    if (!node) return true;
    bool even = depth % 2 == 0;
    if (even == (node->val % 2 == 0)) return false;
    if (depth == last->len) {
        vec_push(last, node->val);
    } else {
        int before = last->data[depth];
        if (even ? node->val <= before : node->val >= before) return false;
        last->data[depth] = node->val;
    }
    return fits(node->left, depth + 1, last) && fits(node->right, depth + 1, last);
}

bool is_even_odd_tree(const TreeNode *root) {
    Vec last = {0};
    bool result = fits(root, 0, &last);
    vec_free(&last);
    return result;
}
