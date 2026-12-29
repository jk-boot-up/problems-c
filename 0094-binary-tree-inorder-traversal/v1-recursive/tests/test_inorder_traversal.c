#include "inorder_traversal.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    TreeNode *a = TREE(1, NIL, 2, 3), *b = TREE(1, 2, 3, 4, 5);
    CHECK_VEC("[1,3,2]", inorder_traversal(a));
    CHECK_VEC("[4,2,5,1,3]", inorder_traversal(b));
    CHECK_VEC("[]", inorder_traversal(NULL));
    tree_free(a);
    tree_free(b);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
