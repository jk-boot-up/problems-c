#include "zigzag_level_order.h"

#include "tree_node.h"
#include "util.h"
#include "vec.h"

static void collect(const TreeNode *node, int depth, Vec2 *levels) {
    if (!node) return;
    if (depth == levels->len) vec2_push(levels, (Vec){0});
    vec_push(&levels->data[depth], node->val);
    collect(node->left, depth + 1, levels);
    collect(node->right, depth + 1, levels);
}

Vec2 zigzag_level_order(const TreeNode *root) {
    Vec2 levels = {0};
    collect(root, 0, &levels);
    for (int depth = 1; depth < levels.len; depth += 2) {
        Vec *level = &levels.data[depth];
        for (int l = 0, r = level->len - 1; l < r; l++, r--) swap_int(&level->data[l], &level->data[r]);
    }
    return levels;
}
