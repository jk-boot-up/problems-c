#include "recover_tree.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "tree_node.h"

TreeNode *recover_from_preorder(const char *traversal) {
    TreeNode **path = xmalloc((strlen(traversal) + 1) * sizeof *path); /* path[d]: the current node at depth d */
    path[0] = NULL;
    while (*traversal) {
        int depth = 0, value = 0;
        for (; *traversal == '-'; traversal++) depth++;
        for (; isdigit((unsigned char)*traversal); traversal++) value = 10 * value + *traversal - '0';
        TreeNode *node = tree_node(value, NULL, NULL);
        path[depth] = node;
        if (depth == 0) continue;
        TreeNode *parent = path[depth - 1];
        if (parent->left) parent->right = node;
        else parent->left = node;
    }
    TreeNode *root = path[0];
    free(path);
    return root;
}
