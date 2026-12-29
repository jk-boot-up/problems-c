#include "binary_tree_paths.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

static StrVec paths(TreeNode *root) {
    StrVec result = binary_tree_paths(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_STRVEC("[1->2->5,1->3]", paths(TREE(1, 2, 3, NIL, 5)));
    CHECK_STRVEC("[1]", paths(TREE(1)));
    CHECK_STRVEC("[-1->-2]", paths(TREE(-1, -2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
