#include "level_order_bottom.h"

#include "tree_node.h"
#include "vec.h"

static void visit(const TreeNode *node, int depth, Vec2 *levels) {
    if (!node) return;
    if (depth == levels->len) vec2_push(levels, (Vec){0});
    vec_push(&levels->data[depth], node->val);
    visit(node->left, depth + 1, levels);
    visit(node->right, depth + 1, levels);
}

Vec2 level_order_bottom(const TreeNode *root) {
    Vec2 levels = {0};
    visit(root, 0, &levels);
    for (int l = 0, r = levels.len - 1; l < r; l++, r--) {
        Vec t = levels.data[l];
        levels.data[l] = levels.data[r];
        levels.data[r] = t;
    }
    return levels;
}
