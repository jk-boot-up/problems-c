#include "binary_tree_paths.h"

#include <stdlib.h>

#include "tree_node.h"
#include "util.h"
#include "vec.h"

static void dfs(const TreeNode *node, StrBuf *path, StrVec *out) {
    if (!node) return;
    int mark = path->len;
    if (mark > 0) sb_str(path, "->");
    sb_int(path, node->val);
    if (!node->left && !node->right) strvec_push(out, copy_mem(path->data, path->len));
    dfs(node->left, path, out);
    dfs(node->right, path, out);
    path->len = mark;
}

StrVec binary_tree_paths(const TreeNode *root) {
    StrVec out = {0};
    StrBuf path = {0};
    dfs(root, &path, &out);
    free(path.data);
    return out;
}
