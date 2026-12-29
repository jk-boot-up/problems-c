#include "path_sum_iii.h"

#include "hash_map.h"
#include "tree_node.h"

/* prefix counts the sums from the root to each node above this one. */
static int dfs(const TreeNode *n, long long sum, int target, HashMap *prefix) {
    if (!n) return 0;
    sum += n->val;
    int count = (int)map_get(prefix, sum - target, 0);
    ++*map_at(prefix, sum);
    count += dfs(n->left, sum, target, prefix) + dfs(n->right, sum, target, prefix);
    --*map_at(prefix, sum);
    return count;
}

int path_sum(const TreeNode *root, int target_sum) {
    HashMap prefix = {0};
    map_put(&prefix, 0, 1);
    int count = dfs(root, 0, target_sum, &prefix);
    map_free(&prefix);
    return count;
}
