#include "minimum_distance_bst.h"
#include "tree_node.h"
#include "test.h"

static int difference(TreeNode *root) {
    int result = min_diff_in_bst(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(1, difference(TREE(4, 2, 6, 1, 3)));
    CHECK_INT(1, difference(TREE(1, 0, 48, NIL, NIL, 12, 49)));
    CHECK_INT(1, difference(TREE(90, 69, NIL, 49, 89, NIL, 52)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
