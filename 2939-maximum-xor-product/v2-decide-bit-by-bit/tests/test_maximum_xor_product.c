#include "maximum_xor_product.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(98, maximum_xor_product(12, 5, 4));
    CHECK_INT(930, maximum_xor_product(6, 7, 5));
    CHECK_INT(12, maximum_xor_product(1, 6, 3));
    CHECK_INT(30, maximum_xor_product(5, 6, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
