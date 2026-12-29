#include "nary_preorder.h"
#include "vec.h"
#include "test.h"

#define NODES(...) (const Node[]){__VA_ARGS__}
#define LEAF(v) {.val = (v)}
#define N(v, ...) {.val = (v), .count = (int)(sizeof(NODES(__VA_ARGS__)) / sizeof(Node)), .children = NODES(__VA_ARGS__)}

TEST(examples) {
    Node small = N(1, N(3, LEAF(5), LEAF(6)), LEAF(2), LEAF(4));
    CHECK_VEC("[1,3,5,6,2,4]", preorder(&small));
    CHECK_VEC("[]", preorder(NULL));
    Node large = N(1, LEAF(2), N(3, LEAF(6), N(7, N(11, LEAF(14)))), N(4, N(8, LEAF(12))), N(5, N(9, LEAF(13)), LEAF(10)));
    CHECK_VEC("[1,2,3,6,7,11,14,4,8,12,5,9,13,10]", preorder(&large));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
