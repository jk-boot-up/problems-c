#include "distance_k.h"
#include "tree_node.h"
#include "util.h"
#include "vec.h"
#include "test.h"

static Vec run(TreeNode *root, int target, int k) {
    Vec out = distance_k(root, tree_find(root, target), k);
    sort_ints(out.data, out.len);
    return out;
}

TEST(examples) {
    TreeNode *root = TREE(3, 5, 1, 6, 2, 0, 8, NIL, NIL, 7, 4), *single = TREE(1);
    CHECK_VEC("[1,4,7]", run(root, 5, 2));
    CHECK_VEC("[5]", run(root, 5, 0));
    CHECK_VEC("[0,2,6,8]", run(root, 3, 2));
    CHECK_VEC("[]", run(single, 1, 3));
    CHECK_VEC("[1]", run(root, 7, 4));
    tree_free(root);
    tree_free(single);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
