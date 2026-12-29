#include "flatten_tree.h"
#include "tree_node.h"
#include "test.h"

TEST(example) {
    TreeNode *root = TREE(1, 2, 5, 3, 4, NIL, 6);
    flatten(root);
    CHECK_TREE("[1,null,2,null,3,null,4,null,5,null,6]", root);
}

TEST(empty) {
    flatten(NULL);
}

TEST(left_only) {
    TreeNode *root = TREE(1, 2);
    flatten(root);
    CHECK_TREE("[1,null,2]", root);
}

int main(void) {
    RUN(example);
    RUN(empty);
    RUN(left_only);
    return test_failures != 0;
}
