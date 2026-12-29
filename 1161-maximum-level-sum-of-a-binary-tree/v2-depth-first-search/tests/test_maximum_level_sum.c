#include "maximum_level_sum.h"
#include "tree_node.h"
#include "test.h"

static int level_and_free(TreeNode *root) {
    int result = max_level_sum(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(2, level_and_free(TREE(1, 7, 0, 7, -8, NIL, NIL)));
    CHECK_INT(2, level_and_free(TREE(989, NIL, 10250, 98693, -89388, NIL, NIL, NIL, -32127)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
