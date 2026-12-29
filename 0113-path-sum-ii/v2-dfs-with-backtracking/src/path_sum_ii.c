#include "path_sum_ii.h"

#include "tree_node.h"
#include "vec.h"

static void dfs(const TreeNode *n, int remaining, Vec *path, Vec2 *out) {
    if (!n) return;
    vec_push(path, n->val);
    remaining -= n->val;
    if (!n->left && !n->right && remaining == 0) vec2_push(out, vec_copy(path->data, path->len));
    dfs(n->left, remaining, path, out);
    dfs(n->right, remaining, path, out);
    vec_pop(path);
}

Vec2 path_sum(const TreeNode *root, int target_sum) {
    Vec2 out = {0};
    Vec path = {0};
    dfs(root, target_sum, &path, &out);
    vec_free(&path);
    return out;
}
