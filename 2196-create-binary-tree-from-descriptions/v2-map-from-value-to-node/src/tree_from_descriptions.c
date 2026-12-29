#include "tree_from_descriptions.h"

#include <stdlib.h>

#include "hash_map.h"
#include "tree_node.h"

static TreeNode *node_of(HashMap *nodes, int value) {
    long long *node = map_at(nodes, value);
    if (!*node) *node = (intptr_t)tree_node(value, NULL, NULL);
    return (TreeNode *)(intptr_t)*node;
}

TreeNode *create_binary_tree(int (*descriptions)[3], int n) {
    HashMap nodes = {0}, children = {0}; /* value -> pointer to its node; the values of all children */
    for (int i = 0; i < n; i++) {
        TreeNode *parent = node_of(&nodes, descriptions[i][0]), *child = node_of(&nodes, descriptions[i][1]);
        if (descriptions[i][2] == 1) parent->left = child;
        else parent->right = child;
        map_add(&children, descriptions[i][1]);
    }
    int i = 0;
    while (map_has(&children, descriptions[i][0])) i++;
    TreeNode *root = node_of(&nodes, descriptions[i][0]);
    map_free(&nodes);
    map_free(&children);
    return root;
}
