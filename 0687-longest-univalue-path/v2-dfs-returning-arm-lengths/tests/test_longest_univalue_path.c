#include "longest_univalue_path.h"
#include "tree_node.h"
#include "test.h"

static int path_and_free(TreeNode *root) {
    int result = longest_univalue_path(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(2, path_and_free(TREE(5, 4, 5, 1, 1, NIL, 5)));
    CHECK_INT(2, path_and_free(TREE(1, 4, 5, 4, 4, NIL, 5)));
    CHECK_INT(0, path_and_free(NULL));
    CHECK_INT(4, path_and_free(TREE(1, 1, 1, 1, 1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
