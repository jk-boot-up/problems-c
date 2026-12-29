#include "populating_next_right.h"
#include "test.h"

TEST(example) {
    Node n4 = {.val = 4}, n5 = {.val = 5}, n7 = {.val = 7};
    Node n2 = {2, &n4, &n5, NULL}, n3 = {3, NULL, &n7, NULL}, root = {1, &n2, &n3, NULL};
    CHECK(connect(&root) == &root);
    CHECK(root.next == NULL);
    CHECK(n2.next == &n3 && n3.next == NULL);
    CHECK(n4.next == &n5 && n5.next == &n7 && n7.next == NULL);
}

TEST(empty) {
    CHECK(connect(NULL) == NULL);
}

int main(void) {
    RUN(example);
    RUN(empty);
    return test_failures != 0;
}
