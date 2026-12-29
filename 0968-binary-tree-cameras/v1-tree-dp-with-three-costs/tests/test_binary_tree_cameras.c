#include "binary_tree_cameras.h"
#include "tree_node.h"
#include "test.h"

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

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
