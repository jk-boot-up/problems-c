#include "product_except_self.h"
#include "test.h"

TEST(example1) {
    int *answer = product_except_self(INTS(1, 2, 3, 4));
    CHECK_ARR(answer, 4, 24, 12, 8, 6);
    free(answer);
}

TEST(with_zero) {
    int *answer = product_except_self(INTS(-1, 1, 0, -3, 3));
    CHECK_ARR(answer, 5, 0, 0, 9, 0, 0);
    free(answer);
}

TEST(two_elements) {
    int *answer = product_except_self(INTS(2, 3));
    CHECK_ARR(answer, 2, 3, 2);
    free(answer);
}

int main(void) {
    RUN(example1);
    RUN(with_zero);
    RUN(two_elements);
    return test_failures != 0;
}
