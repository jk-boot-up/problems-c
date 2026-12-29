#include "house_robber_iii.h"

#include "tree_node.h"
#include "util.h"

typedef struct {
    int take; /* best if this node is robbed */
    int skip; /* best if it is not */
} Best;

static Best dfs(const TreeNode *n) {
    if (!n) return (Best){0, 0};
    Best l = dfs(n->left), r = dfs(n->right);
    return (Best){n->val + l.skip + r.skip, imax(l.take, l.skip) + imax(r.take, r.skip)};
}

int rob(const TreeNode *root) {
    Best best = dfs(root);
    return imax(best.take, best.skip);
}
