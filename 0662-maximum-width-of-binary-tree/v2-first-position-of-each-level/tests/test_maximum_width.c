#include "maximum_width.h"
#include "tree_node.h"
#include "test.h"

static int width_and_free(TreeNode *root) {
    int result = width_of_binary_tree(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(4, width_and_free(TREE(1, 3, 2, 5, 3, NIL, 9)));
    CHECK_INT(7, width_and_free(TREE(1, 3, 2, 5, NIL, NIL, 9, 6, NIL, 7)));
    CHECK_INT(2, width_and_free(TREE(1, 3, 2, 5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
