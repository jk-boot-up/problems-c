#include "maximum_product_of_three.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, maximum_product(INTS(1, 2, 3)));
    CHECK_INT(24, maximum_product(INTS(1, 2, 3, 4)));
    CHECK_INT(-6, maximum_product(INTS(-1, -2, -3)));
    CHECK_INT(300, maximum_product(INTS(-10, -10, 1, 3, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
