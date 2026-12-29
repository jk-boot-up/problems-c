#include "tree_from_pre_post.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

static void orders(const TreeNode *t, Vec *pre, Vec *post) {
    if (!t) return;
    vec_push(pre, t->val);
    orders(t->left, pre, post);
    orders(t->right, pre, post);
    vec_push(post, t->val);
}

static void check(const int *pre, const int *post, int n) {
    TreeNode *root = construct_from_pre_post(pre, post, n);
    Vec a = {0}, b = {0};
    orders(root, &a, &b);
    CHECK_INT(n, a.len);
    CHECK(memcmp(pre, a.data, (size_t)n * sizeof *pre) == 0);
    CHECK(memcmp(post, b.data, (size_t)n * sizeof *post) == 0);
    vec_free(&a);
    vec_free(&b);
    tree_free(root);
}

TEST(examples) {
    check((int[]){1, 2, 4, 5, 3, 6, 7}, INTS(4, 5, 2, 6, 7, 3, 1));
    check((int[]){1}, INTS(1));
    check((int[]){2, 1, 3}, INTS(3, 1, 2));
    check((int[]){1, 2, 3, 4, 5}, INTS(3, 4, 2, 5, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
