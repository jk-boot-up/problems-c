#include "fair_candy_swap.h"
#include "test.h"

TEST(examples) {
    int out[2];
    fair_candy_swap(INTS(1, 1), INTS(2, 2), out);
    CHECK_ARR(out, 2, 1, 2);
    fair_candy_swap(INTS(1, 2), INTS(2, 3), out);
    CHECK_ARR(out, 2, 1, 2);
    fair_candy_swap(INTS(2), INTS(1, 3), out);
    CHECK_ARR(out, 2, 2, 3);
    fair_candy_swap(INTS(1, 2, 5), INTS(2, 4), out);
    CHECK_ARR(out, 2, 5, 4);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
