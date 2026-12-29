#include "level_order_traversal.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

TEST(example) {
    TreeNode *root = TREE(3, 9, 20, NIL, NIL, 15, 7);
    CHECK_VEC2("[[3],[9,20],[15,7]]", level_order(root));
    tree_free(root);
}

TEST(empty) {
    CHECK_VEC2("[]", level_order(NULL));
}

int main(void) {
    RUN(example);
    RUN(empty);
    return test_failures != 0;
}
