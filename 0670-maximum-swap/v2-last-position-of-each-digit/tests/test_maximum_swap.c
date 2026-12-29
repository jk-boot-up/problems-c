#include "maximum_swap.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7236, maximum_swap(2736));
    CHECK_INT(9973, maximum_swap(9973));
    CHECK_INT(9913, maximum_swap(1993));
    CHECK_INT(98863, maximum_swap(98368));
    CHECK_INT(0, maximum_swap(0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
