#include "path_sum_iii.h"
#include "tree_node.h"
#include "test.h"

static int count_and_free(TreeNode *root, int target) {
    int result = path_sum(root, target);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(3, count_and_free(TREE(10, 5, -3, 3, 2, NIL, 11, 3, -2, NIL, 1), 8));
    CHECK_INT(3, count_and_free(TREE(5, 4, 8, 11, NIL, 13, 4, 7, 2, NIL, NIL, 5, 1), 22));
}

TEST(large_values) {
    TreeNode *root = TREE(1000000000, 1000000000, NIL, 294967296, NIL, 1000000000, NIL, 1000000000, NIL, 1000000000);
    CHECK_INT(0, count_and_free(root, 0));
}

int main(void) {
    RUN(examples);
    RUN(large_values);
    return test_failures != 0;
}
