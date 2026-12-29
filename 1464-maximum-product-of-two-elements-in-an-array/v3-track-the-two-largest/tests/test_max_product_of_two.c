#include "max_product_of_two.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(12, max_product(INTS(3, 4, 5, 2)));
    CHECK_INT(16, max_product(INTS(1, 5, 4, 5)));
    CHECK_INT(12, max_product(INTS(3, 7)));
    CHECK_INT(0, max_product(INTS(1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
