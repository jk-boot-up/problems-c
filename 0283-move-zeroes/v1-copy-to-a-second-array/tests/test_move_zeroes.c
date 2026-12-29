#include "move_zeroes.h"
#include "test.h"

TEST(example) {
    int a[] = {0, 1, 0, 3, 12};
    move_zeroes(a, 5);
    CHECK_ARR(a, 5, 1, 3, 12, 0, 0);
}

TEST(no_zeros) {
    int a[] = {1, 2};
    move_zeroes(a, 2);
    CHECK_ARR(a, 2, 1, 2);
}

int main(void) {
    RUN(example);
    RUN(no_zeros);
    return test_failures != 0;
}
