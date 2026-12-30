#include "zigzag_level_order.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "vec.h"

Vec2 zigzag_level_order(const TreeNode *root) {
    Vec2 out = {0};
    if (!root) return out;
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    bool left_to_right = true;
    queue[tail++] = root;
    while (head < tail) {
        int width = tail - head;
        Vec level = {xmalloc((size_t)width * sizeof(int)), width, width};
        for (int i = 0; i < width; i++) {
            const TreeNode *n = queue[head++];
            level.data[left_to_right ? i : width - 1 - i] = n->val;
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        vec2_push(&out, level);
        left_to_right = !left_to_right;
    }
    free(queue);
    return out;
}
