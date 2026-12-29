#include "all_elements_two_bst.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

static Vec all(TreeNode *a, TreeNode *b) {
    Vec out = get_all_elements(a, b);
    tree_free(a);
    tree_free(b);
    return out;
}

TEST(examples) {
    CHECK_VEC("[0,1,1,2,3,4]", all(TREE(2, 1, 4), TREE(1, 0, 3)));
    CHECK_VEC("[1,1,8,8]", all(TREE(1, NIL, 8), TREE(8, 1)));
    CHECK_VEC("[5]", all(NULL, TREE(5)));
    CHECK_VEC("[]", all(NULL, NULL));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
