#include "level_order_bottom.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "tree_node.h"
#include "vec.h"

Vec2 level_order_bottom(const TreeNode *root) {
    Vec2 out = {0};
    if (!root) return out;
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        Vec level = {0};
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            vec_push(&level, n->val);
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        vec2_push(&out, level); /* makes room for one more level */
        memmove(out.data + 1, out.data, (size_t)(out.len - 1) * sizeof *out.data);
        out.data[0] = level;
    }
    free(queue);
    return out;
}
