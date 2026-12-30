#include "cousins_in_tree.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

bool is_cousins(const TreeNode *root, int x, int y) {
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0, found = 0;
    bool siblings = false;
    queue[tail++] = root;
    while (head < tail && found == 0) {
        for (int end = tail; head < end; head++) {
            const TreeNode *both[] = {queue[head]->left, queue[head]->right};
            int children = 0; /* how many are x or y */
            for (int i = 0; i < 2; i++) {
                if (!both[i]) continue;
                queue[tail++] = both[i];
                children += both[i]->val == x || both[i]->val == y;
            }
            siblings |= children == 2;
            found += children;
        }
    }
    free(queue);
    return found == 2 && !siblings;
}
