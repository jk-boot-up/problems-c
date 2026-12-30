#include "leaf_similar_trees.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

typedef struct {
    const TreeNode **nodes;
    int size;
} Stack;

static Stack start(const TreeNode *root) {
    Stack s = {xmalloc((size_t)tree_size(root) * sizeof *s.nodes), 1};
    s.nodes[0] = root;
    return s;
}

static int next_leaf(Stack *s) {
    while (true) {
        const TreeNode *node = s->nodes[--s->size];
        if (!node->left && !node->right) return node->val;
        if (node->right) s->nodes[s->size++] = node->right;
        if (node->left) s->nodes[s->size++] = node->left;
    }
}

bool leaf_similar(const TreeNode *root1, const TreeNode *root2) {
    Stack a = start(root1), b = start(root2);
    bool same = true;
    while (same && a.size > 0 && b.size > 0) same = next_leaf(&a) == next_leaf(&b);
    same = same && a.size == 0 && b.size == 0;
    free(a.nodes);
    free(b.nodes);
    return same;
}
