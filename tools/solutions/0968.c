//// h
/* A camera watches its node, the parent and the children. Returns the fewest cameras that watch all nodes. */
int min_camera_cover(const TreeNode *root);
//// v1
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
//// v2
typedef enum { UNCOVERED, CAMERA, COVERED } State;

static State place(const TreeNode *node, int *cameras) {
    if (!node) return COVERED;
    State left = place(node->left, cameras), right = place(node->right, cameras);
    if (left == UNCOVERED || right == UNCOVERED) {
        ++*cameras;
        return CAMERA;
    }
    return left == CAMERA || right == CAMERA ? COVERED : UNCOVERED;
}

int min_camera_cover(const TreeNode *root) {
    int cameras = 0;
    if (place(root, &cameras) == UNCOVERED) cameras++;
    return cameras;
}
//// test
static int cover_and_free(TreeNode *root) {
    int result = min_camera_cover(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(1, cover_and_free(TREE(0, 0, NIL, 0, 0)));
    CHECK_INT(2, cover_and_free(TREE(0, 0, NIL, 0, NIL, 0, NIL, NIL, 0)));
    CHECK_INT(1, cover_and_free(TREE(0)));
    CHECK_INT(2, cover_and_free(TREE(0, 0, 0, 0, 0, 0, 0)));
}
