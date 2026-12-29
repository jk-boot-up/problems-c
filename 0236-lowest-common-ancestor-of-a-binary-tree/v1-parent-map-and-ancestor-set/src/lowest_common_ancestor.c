#include "lowest_common_ancestor.h"

#include "hash_map.h"
#include "tree_node.h"

static long long address(const TreeNode *n) { return (long long)(intptr_t)n; }

/* Stores the parent of every node below n. */
static void link_parents(const TreeNode *n, HashMap *parent) {
    const TreeNode *children[] = {n->left, n->right};
    for (int i = 0; i < 2; i++) {
        if (!children[i]) continue;
        map_put(parent, address(children[i]), address(n));
        link_parents(children[i], parent);
    }
}

TreeNode *lowest_common_ancestor(TreeNode *root, const TreeNode *p, const TreeNode *q) {
    HashMap parent = {0}, ancestors = {0};
    link_parents(root, &parent);
    for (long long a = address(p); a; a = map_get(&parent, a, 0)) map_add(&ancestors, a);
    long long b = address(q);
    while (!map_has(&ancestors, b)) b = map_get(&parent, b, 0);
    map_free(&parent);
    map_free(&ancestors);
    return (TreeNode *)(intptr_t)b;
}
