#include "delete_nodes_forest.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "tree_node.h"

int del_nodes(TreeNode *root, const int *to_delete, int count, TreeNode **roots) {
    HashMap deleted = {0};
    TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int size = 0, head = 0, tail = 0;
    for (int i = 0; i < count; i++) map_add(&deleted, to_delete[i]);
    if (!map_has(&deleted, root->val)) roots[size++] = root;
    queue[tail++] = root;
    while (head < tail) {
        TreeNode *node = queue[head++], **links[] = {&node->left, &node->right};
        bool gone = map_has(&deleted, node->val);
        for (int i = 0; i < 2; i++) {
            TreeNode *child = *links[i];
            if (!child) continue;
            queue[tail++] = child;
            if (map_has(&deleted, child->val)) *links[i] = NULL;
            else if (gone) roots[size++] = child;
        }
        if (gone) free(node);
    }
    free(queue);
    map_free(&deleted);
    return size;
}
