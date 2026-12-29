#include "maximum_depth.h"
#include "tree_node.h"
#include "test.h"

static int depth_and_free(TreeNode *root) {
    int depth = max_depth(root);
    tree_free(root);
    return depth;
}

TEST(balanced) {
    CHECK_INT(3, depth_and_free(TREE(3, 9, 20, NIL, NIL, 15, 7)));
}

TEST(right_only) {
    CHECK_INT(2, depth_and_free(TREE(1, NIL, 2)));
}

TEST(empty) {
    CHECK_INT(0, max_depth(NULL));
}

int main(void) {
    RUN(balanced);
    RUN(right_only);
    RUN(empty);
    return test_failures != 0;
}
