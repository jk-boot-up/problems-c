#include "balance_tree.h"
#include "tree_node.h"
#include "util.h"
#include "vec.h"
#include "test.h"

static int height(const TreeNode *t, Vec *order) {
    if (!t) return 0;
    int l = height(t->left, order);
    vec_push(order, t->val);
    int r = height(t->right, order);
    CHECK(abs(l - r) <= 1);
    return imax(l, r) + 1;
}

static void check(int expected, const char *values, TreeNode *root) {
    Vec order = {0};
    root = balance_bst(root);
    CHECK_INT(expected, height(root, &order));
    CHECK_VEC(values, order);
    tree_free(root);
}

TEST(examples) {
    check(3, "[1,2,3,4]", TREE(1, NIL, 2, NIL, 3, NIL, 4));
    check(2, "[1,2,3]", TREE(2, 1, 3));
    check(3, "[3,4,5,6,7]", TREE(6, 5, 7, 4, NIL, NIL, NIL, 3));
    check(1, "[8]", TREE(8));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
