#include "next_permutation.h"
#include "test.h"

TEST(examples) {
    int a[] = {1, 2, 3}, b[] = {3, 2, 1}, c[] = {1, 1, 5};
    next_permutation(a, 3);
    CHECK_ARR(a, 3, 1, 3, 2);
    next_permutation(b, 3);
    CHECK_ARR(b, 3, 1, 2, 3);
    next_permutation(c, 3);
    CHECK_ARR(c, 3, 1, 5, 1);
}

TEST(middle) {
    int a[] = {1, 2, 3, 1};
    next_permutation(a, 4);
    CHECK_ARR(a, 4, 1, 3, 1, 2);
}

int main(void) {
    RUN(examples);
    RUN(middle);
    return test_failures != 0;
}
