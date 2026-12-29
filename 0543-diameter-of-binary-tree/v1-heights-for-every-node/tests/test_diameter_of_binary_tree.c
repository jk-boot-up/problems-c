#include "diameter_of_binary_tree.h"
#include "tree_node.h"
#include "test.h"

static int diameter(TreeNode *root) {
    int result = diameter_of_binary_tree(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(3, diameter(TREE(1, 2, 3, 4, 5)));
    CHECK_INT(1, diameter(TREE(1, 2)));
}

TEST(not_through_root) {
    CHECK_INT(4, diameter(TREE(1, 2, NIL, 3, 4, 5, NIL, NIL, 6)));
}

int main(void) {
    RUN(examples);
    RUN(not_through_root);
    return test_failures != 0;
}
