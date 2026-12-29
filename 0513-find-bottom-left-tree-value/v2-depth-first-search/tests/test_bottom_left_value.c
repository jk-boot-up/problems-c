#include "bottom_left_value.h"
#include "tree_node.h"
#include "test.h"

static int value_and_free(TreeNode *root) {
    int result = find_bottom_left_value(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(1, value_and_free(TREE(2, 1, 3)));
    CHECK_INT(7, value_and_free(TREE(1, 2, 3, 4, NIL, 5, 6, NIL, NIL, 7)));
    CHECK_INT(5, value_and_free(TREE(5)));
    CHECK_INT(3, value_and_free(TREE(1, NIL, 2, NIL, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
