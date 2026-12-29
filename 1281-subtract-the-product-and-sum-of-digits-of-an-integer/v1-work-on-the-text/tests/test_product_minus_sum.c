#include "product_minus_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(15, subtract_product_and_sum(234));
    CHECK_INT(21, subtract_product_and_sum(4421));
    CHECK_INT(0, subtract_product_and_sum(7));
    CHECK_INT(-1, subtract_product_and_sum(100000));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
