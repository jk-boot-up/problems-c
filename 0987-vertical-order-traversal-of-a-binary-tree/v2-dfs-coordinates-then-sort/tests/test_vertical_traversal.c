#include "vertical_traversal.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

static Vec2 traversal(TreeNode *root) {
    Vec2 columns = vertical_traversal(root);
    tree_free(root);
    return columns;
}

TEST(examples) {
    CHECK_VEC2("[[9],[3,15],[20],[7]]", traversal(TREE(3, 9, 20, NIL, NIL, 15, 7)));
    CHECK_VEC2("[[4],[2],[1,5,6],[3],[7]]", traversal(TREE(1, 2, 3, 4, 5, 6, 7)));
    CHECK_VEC2("[[4],[2],[1,5,6],[3],[7]]", traversal(TREE(1, 2, 3, 4, 6, 5, 7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
