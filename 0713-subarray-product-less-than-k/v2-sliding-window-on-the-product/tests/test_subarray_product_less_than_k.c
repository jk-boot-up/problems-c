#include "subarray_product_less_than_k.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, num_subarray_product_less_than_k(INTS(10, 5, 2, 6), 100));
    CHECK_INT(0, num_subarray_product_less_than_k(INTS(1, 2, 3), 0));
    CHECK_INT(0, num_subarray_product_less_than_k(INTS(1, 1, 1), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
