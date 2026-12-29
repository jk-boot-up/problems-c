#include "tree_from_descriptions.h"

#include <stdbool.h>
#include <stdlib.h>

#include "tree_node.h"

static TreeNode *build(int (*descriptions)[3], int n, int value) {
    TreeNode *node = tree_node(value, NULL, NULL);
    for (int i = 0; i < n; i++) {
        if (descriptions[i][0] != value) continue;
        TreeNode *child = build(descriptions, n, descriptions[i][1]);
        if (descriptions[i][2] == 1) node->left = child;
        else node->right = child;
    }
    return node;
}

TreeNode *create_binary_tree(int (*descriptions)[3], int n) {
    int root = descriptions[0][0];
    for (bool moved = true; moved;) { /* go up to the root */
        moved = false;
        for (int i = 0; i < n; i++) {
            if (descriptions[i][1] != root) continue;
            root = descriptions[i][0];
            moved = true;
        }
    }
    return build(descriptions, n, root);
}
