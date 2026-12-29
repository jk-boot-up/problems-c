#include "kth_product.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, kth_smallest_product(INTS(2, 5), INTS(3, 4), 2));
    CHECK_INT(0, kth_smallest_product(INTS(-4, -2, 0, 3), INTS(2, 4), 6));
    CHECK_INT(-6, kth_smallest_product(INTS(-2, -1, 0, 1, 2), INTS(-3, -1, 2, 4, 5), 3));
    CHECK_INT(10000000000, kth_smallest_product(INTS(-100000, 100000), INTS(-100000, 100000), 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
