#include "preorder_traversal.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    TreeNode *a = TREE(1, NIL, 2, 3), *b = TREE(1, 2, 3, 4, 5);
    CHECK_VEC("[1,2,3]", preorder_traversal(a));
    CHECK_VEC("[1,2,4,5,3]", preorder_traversal(b));
    CHECK_VEC("[]", preorder_traversal(NULL));
    tree_free(a);
    tree_free(b);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
