#include "maximum_product_subarray.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, max_product(INTS(2, 3, -2, 4)));
    CHECK_INT(0, max_product(INTS(-2, 0, -1)));
    CHECK_INT(24, max_product(INTS(-2, 3, -4)));
}

TEST(single) {
    CHECK_INT(-3, max_product(INTS(-3)));
}

int main(void) {
    RUN(examples);
    RUN(single);
    return test_failures != 0;
}
