/* Binary tree node used by the LeetCode tree problems. */
#ifndef TREE_NODE_H
#define TREE_NODE_H

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"

typedef struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

/* Marks a missing child in level-order notation. */
#define NIL INT_MIN

static inline TreeNode *tree_node(int val, TreeNode *left, TreeNode *right) {
    TreeNode *node = xmalloc(sizeof *node);
    node->val = val;
    node->left = left;
    node->right = right;
    return node;
}

static inline int tree_size(const TreeNode *root) {
    return root ? 1 + tree_size(root->left) + tree_size(root->right) : 0;
}

/* Builds a tree from LeetCode level-order notation, with NIL for a missing child. */
static inline TreeNode *tree_from(const int *values, int n) {
    if (n == 0 || values[0] == NIL) return NULL;
    TreeNode **queue = xmalloc((size_t)n * sizeof *queue);
    TreeNode *root = queue[0] = tree_node(values[0], NULL, NULL);
    int tail = 1;
    for (int head = 0, i = 1; i < n; head++) {
        if (values[i] != NIL) queue[tail++] = queue[head]->left = tree_node(values[i], NULL, NULL);
        i++;
        if (i < n && values[i] != NIL) queue[tail++] = queue[head]->right = tree_node(values[i], NULL, NULL);
        i++;
    }
    free(queue);
    return root;
}

/* TREE(3, 9, 20, NIL, NIL, 15, 7) builds a tree from level-order notation. */
#define TREE(...) tree_from((const int[]){__VA_ARGS__}, (int)(sizeof((const int[]){__VA_ARGS__}) / sizeof(int)))

/* Level-order notation of a tree with trailing NILs removed. The caller frees the array. */
static inline int *tree_to_array(const TreeNode *root, int *out_n) {
    int cap = 2 * tree_size(root) + 1, head = 0, tail = 0, n = 0;
    int *out = xmalloc((size_t)cap * sizeof *out);
    const TreeNode **queue = xmalloc((size_t)cap * sizeof *queue);
    queue[tail++] = root;
    while (head < tail) {
        const TreeNode *node = queue[head++];
        out[n++] = node ? node->val : NIL;
        if (node) {
            queue[tail++] = node->left;
            queue[tail++] = node->right;
        }
    }
    while (n > 0 && out[n - 1] == NIL) n--;
    free(queue);
    *out_n = n;
    return out;
}

static inline TreeNode *tree_find(TreeNode *root, int val) {
    if (!root || root->val == val) return root;
    TreeNode *found = tree_find(root->left, val);
    return found ? found : tree_find(root->right, val);
}

static inline void tree_free(TreeNode *root) {
    if (!root) return;
    tree_free(root->left);
    tree_free(root->right);
    free(root);
}

#endif
