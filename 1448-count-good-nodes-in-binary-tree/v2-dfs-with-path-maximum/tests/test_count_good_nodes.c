#include "count_good_nodes.h"
#include "tree_node.h"
#include "test.h"

static int count_and_free(TreeNode *root) {
    int result = good_nodes(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(4, count_and_free(TREE(3, 1, 4, 3, NIL, 1, 5)));
    CHECK_INT(3, count_and_free(TREE(3, 3, NIL, 4, 2)));
    CHECK_INT(1, count_and_free(TREE(1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
