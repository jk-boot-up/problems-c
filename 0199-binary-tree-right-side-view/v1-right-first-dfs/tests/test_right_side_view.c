#include "right_side_view.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

static Vec view_and_free(TreeNode *root) {
    Vec view = right_side_view(root);
    tree_free(root);
    return view;
}

TEST(example1) {
    CHECK_VEC("[1,3,4]", view_and_free(TREE(1, 2, 3, NIL, 5, NIL, 4)));
}

TEST(left_deeper) {
    CHECK_VEC("[1,3,4,5]", view_and_free(TREE(1, 2, 3, 4, NIL, NIL, NIL, 5)));
}

TEST(empty) {
    CHECK_VEC("[]", right_side_view(NULL));
}

int main(void) {
    RUN(example1);
    RUN(left_deeper);
    RUN(empty);
    return test_failures != 0;
}
