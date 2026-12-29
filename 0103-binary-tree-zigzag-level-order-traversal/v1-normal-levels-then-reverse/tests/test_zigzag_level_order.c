#include "zigzag_level_order.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

TEST(example) {
    TreeNode *root = TREE(3, 9, 20, NIL, NIL, 15, 7);
    CHECK_VEC2("[[3],[20,9],[15,7]]", zigzag_level_order(root));
    tree_free(root);
}

TEST(four_levels) {
    TreeNode *root = TREE(1, 2, 3, 4, 5, 6, 7, 8);
    CHECK_VEC2("[[1],[3,2],[4,5,6,7],[8]]", zigzag_level_order(root));
    tree_free(root);
}

TEST(empty) {
    CHECK_VEC2("[]", zigzag_level_order(NULL));
}

int main(void) {
    RUN(example);
    RUN(four_levels);
    RUN(empty);
    return test_failures != 0;
}
