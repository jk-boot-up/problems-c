#include "path_sum_ii.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

TEST(example) {
    TreeNode *root = TREE(5, 4, 8, 11, NIL, 13, 4, 7, 2, NIL, NIL, 5, 1);
    CHECK_VEC2("[[5,4,11,2],[5,8,4,5]]", path_sum(root, 22));
    tree_free(root);
}

TEST(none) {
    TreeNode *root = TREE(1, 2, 3);
    CHECK_VEC2("[]", path_sum(root, 5));
    tree_free(root);
}

int main(void) {
    RUN(example);
    RUN(none);
    return test_failures != 0;
}
