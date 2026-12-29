#include "level_order_bottom.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

static Vec2 levels_and_free(TreeNode *root) {
    Vec2 result = level_order_bottom(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_VEC2("[[15,7],[9,20],[3]]", levels_and_free(TREE(3, 9, 20, NIL, NIL, 15, 7)));
    CHECK_VEC2("[]", levels_and_free(NULL));
    CHECK_VEC2("[[1]]", levels_and_free(TREE(1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
