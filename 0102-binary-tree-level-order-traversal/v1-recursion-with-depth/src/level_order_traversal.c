#include "level_order_traversal.h"

#include "tree_node.h"
#include "vec.h"

static void collect(const TreeNode *node, int depth, Vec2 *levels) {
    if (!node) return;
    if (depth == levels->len) vec2_push(levels, (Vec){0});
    vec_push(&levels->data[depth], node->val);
    collect(node->left, depth + 1, levels);
    collect(node->right, depth + 1, levels);
}

Vec2 level_order(const TreeNode *root) {
    Vec2 levels = {0};
    collect(root, 0, &levels);
    return levels;
}
