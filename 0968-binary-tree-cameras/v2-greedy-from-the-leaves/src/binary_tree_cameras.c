#include "binary_tree_cameras.h"

#include "tree_node.h"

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
