#include "path_sum_ii.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "vec.h"

typedef struct {
    const TreeNode *node;
    int left;   /* what is still missing after this node */
    Vec values; /* from the root to this node */
} Way;

static Way extend(const TreeNode *node, int left, const Vec *before) {
    Way way = {node, left - node->val, vec_copy(before->data, before->len)};
    vec_push(&way.values, node->val);
    return way;
}

Vec2 path_sum(const TreeNode *root, int target_sum) {
    Vec2 out = {0};
    if (!root) return out;
    Way *queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = extend(root, target_sum, &(Vec){0});
    while (head < tail) {
        Way way = queue[head++];
        const TreeNode *node = way.node;
        if (node->left) queue[tail++] = extend(node->left, way.left, &way.values);
        if (node->right) queue[tail++] = extend(node->right, way.left, &way.values);
        if (!node->left && !node->right && way.left == 0) vec2_push(&out, way.values);
        else vec_free(&way.values);
    }
    free(queue);
    return out;
}
