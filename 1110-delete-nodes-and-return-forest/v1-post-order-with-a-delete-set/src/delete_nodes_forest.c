#include "delete_nodes_forest.h"

#include <stdbool.h>
#include <stdlib.h>

#include "hash_map.h"
#include "tree_node.h"

typedef struct {
    HashMap deleted;
    TreeNode **roots;
    int size;
} State;

/* Returns the node, or NULL if it was deleted. */
static TreeNode *walk(TreeNode *node, bool parent_gone, State *state) {
    if (!node) return NULL;
    bool gone = map_has(&state->deleted, node->val);
    if (parent_gone && !gone) state->roots[state->size++] = node;
    node->left = walk(node->left, gone, state);
    node->right = walk(node->right, gone, state);
    if (!gone) return node;
    free(node);
    return NULL;
}

int del_nodes(TreeNode *root, const int *to_delete, int count, TreeNode **roots) {
    State state = {.roots = roots};
    for (int i = 0; i < count; i++) map_add(&state.deleted, to_delete[i]);
    walk(root, true, &state);
    map_free(&state.deleted);
    return state.size;
}
