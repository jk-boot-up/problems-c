#include "largest_value_per_row.h"

#include "tree_node.h"
#include "util.h"
#include "vec.h"

static void visit(const TreeNode *node, int depth, Vec *largest) {
    if (!node) return;
    if (depth == largest->len) vec_push(largest, node->val);
    else largest->data[depth] = imax(largest->data[depth], node->val);
    visit(node->left, depth + 1, largest);
    visit(node->right, depth + 1, largest);
}

Vec largest_values(const TreeNode *root) {
    Vec largest = {0};
    visit(root, 0, &largest);
    return largest;
}
