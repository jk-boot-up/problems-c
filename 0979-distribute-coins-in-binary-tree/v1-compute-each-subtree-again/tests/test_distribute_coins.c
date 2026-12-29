#include "distribute_coins.h"
#include "tree_node.h"
#include "test.h"

static int moves_and_free(TreeNode *root) {
    int result = distribute_coins(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(2, moves_and_free(TREE(3, 0, 0)));
    CHECK_INT(3, moves_and_free(TREE(0, 3, 0)));
    CHECK_INT(2, moves_and_free(TREE(1, 0, 2)));
    CHECK_INT(0, moves_and_free(TREE(1)));
    CHECK_INT(4, moves_and_free(TREE(1, 0, 0, NIL, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
