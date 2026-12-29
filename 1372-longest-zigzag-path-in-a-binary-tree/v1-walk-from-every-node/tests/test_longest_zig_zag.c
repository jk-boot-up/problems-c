#include "longest_zig_zag.h"
#include "tree_node.h"
#include "test.h"

static int measure(TreeNode *root) {
    int result = longest_zigzag(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(3, measure(TREE(1, NIL, 1, 1, 1, NIL, NIL, 1, 1, NIL, 1, NIL, NIL, NIL, 1)));
    CHECK_INT(4, measure(TREE(1, 1, 1, NIL, 1, NIL, NIL, 1, 1, NIL, 1)));
    CHECK_INT(0, measure(TREE(1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
