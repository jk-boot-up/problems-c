#include "sum_of_left_leaves.h"
#include "tree_node.h"
#include "test.h"

static int sum_and_free(TreeNode *root) {
    int result = sum_of_left_leaves(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(24, sum_and_free(TREE(3, 9, 20, NIL, NIL, 15, 7)));
    CHECK_INT(0, sum_and_free(TREE(1)));
    CHECK_INT(4, sum_and_free(TREE(1, 2, 3, 4, 5)));
    CHECK_INT(0, sum_and_free(TREE(1, NIL, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
