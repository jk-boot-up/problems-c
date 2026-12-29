#include "binary_tree_cameras.h"

#include "tree_node.h"
#include "util.h"

#define INF 1000000

/* Fewest cameras for a subtree if its root ... */
typedef struct {
    int camera;  /* has a camera */
    int covered; /* has none, but a child has one */
    int open;    /* is not watched yet */
} Costs;

static Costs solve(const TreeNode *node) {
    if (!node) return (Costs){INF, 0, 0};
    Costs l = solve(node->left), r = solve(node->right);
    int left_safe = imin(l.camera, l.covered), right_safe = imin(r.camera, r.covered);
    int camera = 1 + imin(left_safe, l.open) + imin(right_safe, r.open);
    int covered = imin(l.camera + right_safe, r.camera + left_safe);
    return (Costs){imin(camera, INF), imin(covered, INF), imin(l.covered + r.covered, INF)};
}

int min_camera_cover(const TreeNode *root) {
    Costs costs = solve(root);
    return imin(costs.camera, costs.covered);
}
